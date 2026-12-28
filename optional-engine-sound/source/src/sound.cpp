// SPDX-License-Identifier: GPL-3.0-or-later
// Live engine and exhaust sound for one add-on car (car.h). No menu, no keys. It listens to that car's engine while the player drives it,
// plays the sound, and keeps the game's own engine sound of that car quiet meanwhile. Every other vehicle is left alone.
// The synth and the hooks come from motorsport_mod by voidlab5 (GPL-3.0), in src/motorsport; the rest from zVipeer's Garage.
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <memory>
#include <mutex>
#include <string>
#include "motorsport/audio/car_engines.hpp"
#include "motorsport/audio/game_voice.hpp"
#include "motorsport/call_watch.hpp"
#include "motorsport/exhaust_pipes.hpp"
#include "motorsport/stock_engine.hpp"
#include "car.h"
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64;
namespace ms = motorsport; namespace ma = motorsport::audio;
static u8* G = nullptr; static HMODULE self; static std::wstring Folder; static int volume = CAR_VOLUME;
enum : u32 {
    R_PLAYER = 0xAB56E38,                                                       // the player's person
    R_PED_PER = 0xABBEECC, R_PED_TABLE = 0xABBEED8, R_PED_POOLS = 0xABBEEE8,    // parts of a person; 0x47 is what they do
    R_CAR_PER = 0xABBDFE4, R_CAR_TABLE = 0xABBDFF0, R_CAR_POOLS = 0xABBE000,    // parts of a vehicle; 16 gearbox, 18 engine, 50 wheels
    R_ENTITIES = 0xABB6918, R_KINDS = 0xABBF3B0,                                // who sits where goes through these
    R_STEP_CALL = 0x519B86B, R_STEP = 0x519C830, R_TORQUE = 0x519CF90,
    R_FLAME_CALL = 0x8409E6, R_FLAME = 0x4A72C0
};
constexpr u32 STAMP = 0x6AF783D4, IMAGE_SIZE = 0xB06D000;


static void Log(const char* f, ...) {
    char b[600]; va_list a; va_start(a, f); _vsnprintf_s(b, sizeof b, _TRUNCATE, f, a); va_end(a);
    SYSTEMTIME t; GetLocalTime(&t); FILE* h = nullptr;
    if (_wfopen_s(&h, (Folder + CAR_FILE L".log").c_str(), L"a") == 0 && h) { fprintf(h, "%02d:%02d:%02d %s\n", t.wHour, t.wMinute, t.wSecond, b); fclose(h); }
}
static int number(const std::wstring& file, const char* name, int other) {
    FILE* f = nullptr; if (_wfopen_s(&f, file.c_str(), L"r") || !f) return other;
    char b[300], n[40]; int v; while (fgets(b, sizeof b, f)) if (sscanf_s(b, "%39s = %d", n, unsigned(sizeof n), &v) == 2 && !strcmp(n, name)) other = v;
    fclose(f); return other;
}
static bool GameInFront() { HWND h = GetForegroundWindow(); DWORD p = 0; if (h) GetWindowThreadProcessId(h, &p); return p == GetCurrentProcessId(); }
// zVipeer's Garage plays every car, this one too. With its engine sounds on, this mod stays out, so nothing is heard twice.
static bool garagePlays() {
    static u64 at = 0; static bool on = false; const u64 t = GetTickCount64(); if (at && t - at < 2000) return on;
    at = t; const HMODULE m = GetModuleHandleW(L"VehicleGarage.dll"); if (!m) return on = false;
    wchar_t p[MAX_PATH * 2]; GetModuleFileNameW(m, p, MAX_PATH * 2); std::wstring f = p; return on = number(f.substr(0, f.find_last_of(L"\\/") + 1) + L"VehicleGarage.ini", "engine_sounds", 1) != 0;
}

// ======== the car the player drives (reading only) ========
static bool copy(uintptr_t at, void* out, size_t n) { if (at < 0x10000 || at > 0x7FFFFFFF0000ull) return false; __try { memcpy(out, (const void*)at, n); return true; } __except (EXCEPTION_EXECUTE_HANDLER) { return false; } }
template <class T> static bool get(uintptr_t at, T& v) { return copy(at, &v, sizeof v); }
struct Drive { u64 model = 0; uintptr_t vehicle = 0, engine = 0; u32 id = 0; int wheels = 0; };
// Part `slot` of the thing with this number, when its pool has the size this mod knows.
static uintptr_t part(uintptr_t per, uintptr_t table, uintptr_t pools, u32 id, u32 slot, u64 size) {
    u32 k = 0; uintptr_t t = 0, p = 0, base = 0; u64 s = 0; u16 i = 0xffff; const uintptr_t g = uintptr_t(G);
    if (!get(g + per, k) || !k || k > 1024 || !get(g + table, t) || !t || !get(g + pools, p) || !p || !get(t + 2 * (uintptr_t(id & 0x1ffff) * k + slot), i) || i == 0xffff) return 0;
    return get(p + 16 * uintptr_t(slot), base) && base && get(p + 16 * uintptr_t(slot) + 8, s) && s && (!size || s == size) ? base + i * s : 0;
}
static uintptr_t driverOf(u32 vehicle) {
    const auto read = [](uintptr_t at, void* out, size_t n) { return copy(at, out, n); };
    const uintptr_t seats = ms::exhaust::component(read, uintptr_t(G), vehicle, 0x77), g = uintptr_t(G); u32 who = 0, size = 0; uintptr_t pool = 0, first = 0;
    if (!seats || !get(seats + 0x84, who) || who == 0x1ffff || !get(g + R_ENTITIES, pool) || !pool || !get(pool, first) || !get(pool + 8, size)) return 0;
    return first + uintptr_t(who & 0x1ffff) * size;
}
static bool driving(Drive& d) {
    d = Drive(); uintptr_t me = 0, info = 0; u32 id = 0, flags = 0, again = 0; u8 kind = 0;
    if (!get(uintptr_t(G) + R_PLAYER, me) || !me || !get(me + 0x9C, id) || (id & 0x3E0000) != 0x60000) return false;
    const uintptr_t doing = part(R_PED_PER, R_PED_TABLE, R_PED_POOLS, id, 0x47, 0);
    if (!doing || !get(doing + 0x10, flags) || !(flags & 0x20) || !get(doing + 0x898, d.vehicle) || !d.vehicle) return false;
    if (!get(d.vehicle + 0x30, kind) || (kind & 0xFE) != 2 || !get(d.vehicle + 0x9C, d.id) || (d.id & 0x3E0000) != 0x40000 || driverOf(d.id) != me) return false;
    if (!get(d.vehicle + 0x20, info) || !info || !get(info + 0x60, d.model) || !d.model) return false;
    if (const uintptr_t w = part(R_CAR_PER, R_CAR_TABLE, R_CAR_POOLS, d.id, 50, 1024)) (void)get(w + 0x94, d.wheels);
    if (const uintptr_t e = part(R_CAR_PER, R_CAR_TABLE, R_CAR_POOLS, d.id, 18, 536)) d.engine = e + 0xF8;
    return get(d.vehicle + 0x9C, again) && again == d.id;
}

// ======== on the game's own threads ========
static double seconds() noexcept { static const double per = [] { LARGE_INTEGER f{}; QueryPerformanceFrequency(&f); return 1. / double(f.QuadPart); }(); LARGE_INTEGER n{}; QueryPerformanceCounter(&n); return double(n.QuadPart) * per; }
static ma::Feed feed;
static std::atomic<uintptr_t> heardEngine{}; static std::atomic<u32> heardEntity{}, heardCar{}; static std::atomic<u64> heardUntil{}, steps{}, pops{};
static std::atomic<uintptr_t> gameStep{}, gameFlame{}; static ms::CallWatch stepWatch, flameWatch;
static void hear(uintptr_t engine, float speed, float asked, bool cut) noexcept {
    ma::EngineTick t;
    __try { t.running = *(const u8*)(engine + 0xEC) == 1; cut = cut || *(const u8*)(engine + 0x94) != 0; t.boost = *(const float*)(engine + 0x44); } __except (EXCEPTION_EXECUTE_HANDLER) { return; }
    t.at = seconds(); t.car = heardCar.load(std::memory_order_relaxed); t.rpm = speed * 9.5492965855f; t.throttle = asked; t.cut = cut;
    steps.fetch_add(1, std::memory_order_relaxed); (void)feed.ticks.push(t);
}
static void stepCall(uintptr_t engine, float* state, float time) {
    const auto step = (void (*)(uintptr_t, float*, float))gameStep.load(std::memory_order_acquire);
    if (!engine || engine != heardEngine.load(std::memory_order_acquire) || GetTickCount64() > heardUntil.load(std::memory_order_relaxed)) { step(engine, state, time); return; }
    const float asked = state[0], speed = state[1];
    step(engine, state, time);          // shuts the throttle in its state when the limiter or a shift cuts the engine
    hear(engine, speed, asked, asked > 0.02f && state[0] == 0.f);
}
static bool readFlame(uintptr_t sound, uintptr_t settings, u32& entity, u32& effect, float& strength) noexcept {
    __try {
        entity = *(const u32*)(*(const uintptr_t*)(*(const uintptr_t*)(sound + 0x40) + 0xB0) + 0x9C); const u32 n = *(const u32*)(settings + 0x44);
        for (u32 i = 0; i < n && i < 16; i++) { const uintptr_t a = settings + 0x48 + uintptr_t(i) * 8; const u32 k = *(const u32*)a; if (k == 0x56b9106c) effect = *(const u32*)(a + 4); else if (k == 0xefcd993d) strength = *(const float*)(a + 4); }
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
static bool swapLevel(uintptr_t settings, float& level) noexcept { __try { std::swap(*(float*)(settings + 0x150), level); return true; } __except (EXCEPTION_EXECUTE_HANDLER) { return false; } }
static uintptr_t flameCall(uintptr_t engine, u64 asset, uintptr_t handle, uintptr_t settings, u8 attached) {
    u32 entity = 0, effect = 0; float strength = -1, level = -100; bool quiet = false;
    if (GetTickCount64() <= heardUntil.load(std::memory_order_relaxed) && readFlame(engine, settings, entity, effect, strength)) {
        if (entity && entity == heardEntity.load(std::memory_order_acquire)) { pops.fetch_add(1, std::memory_order_relaxed); (void)feed.flames.push({seconds(), heardCar.load(std::memory_order_relaxed), effect, strength}); }
        quiet = ms::stock_engine_held(entity) && swapLevel(settings, level);     // the flame itself stays
    }
    const uintptr_t r = ((uintptr_t(*)(uintptr_t, u64, uintptr_t, uintptr_t, u8))gameFlame.load(std::memory_order_acquire))(engine, asset, handle, settings, attached);
    if (quiet) (void)swapLevel(settings, level);
    return r;
}
static bool listen() {
    static const u8 step[] = {0x56, 0x57, 0x53, 0x48, 0x81, 0xec, 0xb0, 0, 0, 0}, torque[] = {0x48, 0x83, 0xec, 0x58, 0xc5, 0xf8, 0x29, 0x74, 0x24, 0x40, 0xc5, 0xfa, 0x10, 0x99, 0xc4, 0};
    static const u8 beforeStep[] = {0x48, 0x89, 0xd9, 0x4c, 0x89, 0xf2, 0xc5, 0x78, 0x29, 0xfa};
    static const u8 beforeFlame[] = {0x48, 0x8d, 0x7c, 0x24, 0x28, 0xc4, 0xc1, 0x7a, 0x11, 0x84, 0x24, 0x8c, 3, 0, 0, 0x49, 0x89, 0xf8, 0x48, 0x8b, 0x4e, 0x10, 0xc6, 0x44, 0x24, 0x20, 1};
    const uintptr_t g = uintptr_t(G);
    static bool same = false;           // the code is looked at once
    if (!same && (!ms::bytes_match(g + R_STEP, step, sizeof step) || !ms::bytes_match(g + R_TORQUE, torque, sizeof torque))) return false;
    same = true;
    if (!stepWatch.install(g, R_STEP_CALL, R_STEP, beforeStep, uintptr_t(&stepCall), gameStep)) return false;
    static bool told = false; if (!flameWatch.install(g, R_FLAME_CALL, R_FLAME, beforeFlame, uintptr_t(&flameCall), gameFlame) && !told) { told = true; Log("backfires stay the game's own (%s)", flameWatch.reason()); }
    return true;
}

// ======== the sound ========
enum { S_FOOT, S_GARAGE, S_FAILED, S_NO_DEVICE, S_STARTING, S_ON }; static int state = S_FOOT, said = -1; static const char* why = "";
static std::unique_ptr<ma::GameVoice> voice; static ma::WasapiOutput output; static ms::StockEngine stock;
static void stopHearing() { heardEngine.store(0, std::memory_order_release); heardEntity.store(0, std::memory_order_release); heardUntil.store(0, std::memory_order_relaxed); }
struct Now { uintptr_t engine = 0; u32 id = 0, car = 0; ma::Outlets pipes, next; u64 pipesAt = 0, blocks = 0, blocksAt = 0, steps = 0, updates = 0; } static N;
// The ends the car shows now. Another set counts once it has been read twice: parts come and go one at a time.
static bool pipesChanged(bool fresh, u64 t) {
    if (!fresh && t < N.pipesAt) return false;
    N.pipesAt = t + 500; ma::Outlets seen; const auto read = [](uintptr_t at, void* out, size_t n) { return copy(at, out, n); };
    const bool known = ms::exhaust::read_outlets(read, uintptr_t(G), N.id, seen);
    if (fresh) { N.pipes = N.next = known ? seen : ma::Outlets{}; return true; }
    if (!known || ma::same_pipes(seen, N.pipes)) { N.next = N.pipes; return false; }
    const bool settled = ma::same_pipes(seen, N.next); N.next = seen; if (settled) N.pipes = seen; return settled;
}
static int work() {
    const u64 t = GetTickCount64(); Drive d; why = ""; float idle = 0, limit = 0;
    const bool mine = driving(d) && d.model == CAR_MODEL && d.engine, garage = mine && garagePlays();
    if (!mine || garage || !listen()) {
        stopHearing(); stock.give_back(); if (voice) voice->level = 0; N.engine = 0;
        if (mine && !garage) why = stepWatch.reason(); return !mine ? S_FOOT : garage ? S_GARAGE : S_FAILED;
    }
    (void)get(d.engine + 0x74, idle); (void)get(d.engine + 0x70, limit); const bool revs = std::isfinite(idle) && std::isfinite(limit) && idle > 0 && limit > idle && limit < 5000;
    const bool other = d.engine != N.engine || d.id != N.id; if (other) { stopHearing(); N.engine = d.engine; N.id = d.id; }
    if (pipesChanged(other, t)) {      // nothing of the old sound may be taken for the new
        ma::Target to{++N.car, CAR_ENGINE, revs ? idle * 9.5492965855f : 0, revs ? limit * 9.5492965855f : 0, ma::Kit::none, N.pipes}; to.exhaust = CAR_EXHAUST; to.boost = CAR_BOOST; feed.target.put(to);
        Log("%s: %d exhaust ends, idle %.0f, limit %.0f", CAR_NAME, N.pipes.count, idle * 9.549f, limit * 9.549f);
    }
    heardCar.store(N.car, std::memory_order_relaxed); heardUntil.store(t + 1000, std::memory_order_relaxed); heardEntity.store(d.id, std::memory_order_release); heardEngine.store(d.engine, std::memory_order_release);
    if (!voice) { voice = std::make_unique<ma::GameVoice>(feed, &seconds); voice->level = 0; output.open(*voice); }
    // The game's engine goes quiet only while ours can be heard: the device runs, the engine is this car's, and the steps come. In a pause they stop too, but so do the game's sound updates.
    const auto& v = voice->stats(); const u64 blocks = v.blocks.load(), taken = steps.load(), passed = ms::stock_engine_stats().updates;
    if (blocks != N.blocks) { N.blocks = blocks; N.blocksAt = t; } if (taken != N.steps) { N.steps = taken; N.updates = passed; }
    bool on = output.hz > 0 && t - N.blocksAt < 500 && v.car == N.car && passed - N.updates < 2000; if (on && !stock.hold(uintptr_t(G), d.id)) { on = false; why = stock.reason(); }
    if (!on) stock.give_back();
    voice->level = on && GameInFront() ? ma::gain_of(volume) : 0.f;
    return on ? S_ON : output.hz <= 0 && output.error ? S_NO_DEVICE : *why ? S_FAILED : S_STARTING;
}
static void tick() {
    state = work(); if (state == said) return; said = state;
    static const char* const n[] = {"not in this car", "zVipeer's Garage plays this car", "failed, the game's own sound stays", "no sound device", "starting", "playing"}; Log("%s%s%s", n[state], *why ? ": " : "", why);
}

// ======== start ========
static bool okp(u64 v) { return v > 0x10000 && v < 0x7FFFFFFF0000ull && !(v & 1); }
static bool playerIn(u8* b) { u64 p = 0; SIZE_T g = 0; return ReadProcessMemory(GetCurrentProcess(), b + R_PLAYER, &p, 8, &g) && g == 8 && okp(p); }
// While the game starts, its launcher can keep a second, temporary copy of it in memory. Best is the copy with the player in it.
static u8* findGame() {
    MEMORY_BASIC_INFORMATION m; u8* best = nullptr; int rank = 0;
    for (u64 a = 0x10000; a < 0x7FFFFFFF0000ull && VirtualQuery((void*)a, &m, sizeof m); a = u64(m.BaseAddress) + m.RegionSize) {
        if (m.State != MEM_COMMIT || (m.Protect & (PAGE_NOACCESS | PAGE_GUARD)) || m.RegionSize < 0x1000) continue;
        u8 h[0x400]; SIZE_T g = 0; if (!ReadProcessMemory(GetCurrentProcess(), m.BaseAddress, h, sizeof h, &g) || g != sizeof h || *(u16*)h != 0x5A4D) continue;
        const u32 e = *(u32*)(h + 0x3C); if (e > 0x300 || *(u32*)(h + e) != 0x4550 || *(u32*)(h + e + 8) != STAMP || *(u32*)(h + e + 24 + 56) != IMAGE_SIZE) continue;
        u8* b = (u8*)m.BaseAddress; if (playerIn(b)) return b;
        const int r = m.Type == MEM_IMAGE ? 2 : 1; if (r > rank) { rank = r; best = b; }
    }
    return best;
}
static DWORD WINAPI start(void*) {
    wchar_t p[MAX_PATH * 2]; GetModuleFileNameW(self, p, MAX_PATH * 2); Folder = p; Folder.resize(Folder.find_last_of(L"\\/") + 1);
    DeleteFileW((Folder + CAR_FILE L".log").c_str()); Log("Engine sound for the %s 1.0", CAR_NAME); volume = std::min(100, std::max(0, number(Folder + CAR_FILE L".ini", "volume", CAR_VOLUME)));
    for (int i = 0; i < 2400 && !(G = findGame()); i++) Sleep(250);
    if (!G) { Log("this game version was not found: the mod stays off"); return 0; }
    int steady = 0; u64 looked = GetTickCount64();      // only once the player is in the world; until then keep looking, the first copy may be the temporary one
    while (steady < 8) { steady = playerIn(G) ? steady + 1 : 0; if (!steady && GetTickCount64() - looked > 2000) { if (u8* n = findGame()) G = n; looked = GetTickCount64(); } Sleep(250); }
    for (;;) { tick(); Sleep(30); }
}
#ifndef SOUND_TEST
BOOL WINAPI DllMain(HINSTANCE h, DWORD r, void*) { if (r == DLL_PROCESS_ATTACH) { self = h; DisableThreadLibraryCalls(h); if (HANDLE t = CreateThread(nullptr, 0, start, nullptr, 0, nullptr)) CloseHandle(t); } return TRUE; }
#endif
