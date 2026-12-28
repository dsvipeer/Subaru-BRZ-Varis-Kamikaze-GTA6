// SPDX-License-Identifier: GPL-3.0-or-later
// Tests without the game, as in zVipeer's Garage: the real game image laid out in memory, with a made-up player and cars.
//   test.exe <game image> <folder> [VehicleGarage.dll]
#include "../src/sound.cpp"
#include "../src/motorsport/level_hold.hpp"
#include <fstream>
#include <thread>
#include <vector>
static int good = 0, bad = 0;
#define CK(x) do { if (x) good++; else { bad++; printf("FAILED line %d: %s\n", __LINE__, #x); } } while (0)
template <class T> static T& at(uintptr_t p) { return *(T*)p; }
static uintptr_t zero(size_t n) { return uintptr_t(calloc(1, n + 64) ) + 63 & ~uintptr_t(63); }
static bool layOut(const char* file) {
    std::ifstream f(file, std::ios::binary); std::vector<char> h(0x1000); if (!f.read(h.data(), 0x1000)) return false;
    G = (u8*)VirtualAlloc(nullptr, IMAGE_SIZE, MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE); if (!G) return false;
    memcpy(G, h.data(), 0x1000); const auto nt = (IMAGE_NT_HEADERS*)(G + ((IMAGE_DOS_HEADER*)G)->e_lfanew); auto s = IMAGE_FIRST_SECTION(nt);
    for (int i = 0; i < nt->FileHeader.NumberOfSections; i++) { f.seekg(s[i].PointerToRawData); if (s[i].SizeOfRawData) f.read((char*)G + s[i].VirtualAddress, s[i].SizeOfRawData); if (!f) return false; }
    return true;
}
static void stub(u32 rva, const void* fn) { u8* p = G + rva; p[0] = 0x48; p[1] = 0xB8; memcpy(p + 2, &fn, 8); p[10] = 0xFF; p[11] = 0xE0; FlushInstructionCache(GetCurrentProcess(), p, 12); }
static uintptr_t called(u32 site) { uintptr_t p = uintptr_t(G) + site; p += 5 + at<int>(p + 1); return p; }

// ---- the made-up world ----
static uintptr_t me, doing, seats, carTable, carPools, engines, wheels, vehicles[8], soundObj, soundSettings; static const u32 PED = 0x60005;
static u32 carId(int i) { return 0x40010 + i; }
static uintptr_t engineOf(int i) { return engines + 536 * i + 0xF8; }
static void world() {
    const uintptr_t g = uintptr_t(G); me = zero(0x400); at<uintptr_t>(g + R_PLAYER) = me; at<u32>(me + 0x9C) = PED;
    const uintptr_t pt = zero(0x10000), pp = zero(0x1000); at<u32>(g + R_PED_PER) = 0x60; at<uintptr_t>(g + R_PED_TABLE) = pt; at<uintptr_t>(g + R_PED_POOLS) = pp;
    doing = zero(0x4000); at<uintptr_t>(pp + 16 * 0x47) = doing; at<u64>(pp + 16 * 0x47 + 8) = 0x1000; at<u16>(pt + 2 * (5 * 0x60 + 0x47)) = 2; doing += 0x2000;
    carTable = zero(0x10000); carPools = zero(0x1000); at<u32>(g + R_CAR_PER) = 51; at<uintptr_t>(g + R_CAR_TABLE) = carTable; at<uintptr_t>(g + R_CAR_POOLS) = carPools;
    engines = zero(536 * 8); wheels = zero(1024 * 8); at<uintptr_t>(carPools + 16 * 18) = engines; at<u64>(carPools + 16 * 18 + 8) = 536; at<uintptr_t>(carPools + 16 * 50) = wheels; at<u64>(carPools + 16 * 50 + 8) = 1024;
    // seats: the general table of kinds, kind 2 = vehicle
    const uintptr_t k = g + R_KINDS + 2 * 0x238, st = zero(0x10000), sp = zero(0x1000); at<u32>(k + 0x14) = 40; at<u8>(k + 0x77) = 7; at<uintptr_t>(k + 0x20) = st; at<uintptr_t>(k + 0x30) = sp; at<u8>(k + 0x61) = 0xFF; at<u8>(k + 0x78) = 0xFF;
    seats = zero(0x200 * 8); at<uintptr_t>(sp + 16 * 7) = seats; at<u64>(sp + 16 * 7 + 8) = 0x200;
    const uintptr_t pool = zero(0x40); at<uintptr_t>(g + R_ENTITIES) = pool; at<uintptr_t>(pool) = me - 3 * 0x400; at<u32>(pool + 8) = 0x400;   // the player is number 3
    for (int i = 0; i < 8; i++) {
        vehicles[i] = zero(0x200); at<u8>(vehicles[i] + 0x30) = 2; at<u32>(vehicles[i] + 0x9C) = carId(i); at<uintptr_t>(vehicles[i] + 0x20) = zero(0x100);
        for (int slot : {18, 50}) at<u16>(carTable + 2 * ((0x10 + i) * 51 + slot)) = u16(i); at<u16>(st + 2 * ((0x10 + i) * 40 + 7)) = u16(i);
        for (int s = 0; s < 16; s++) at<u32>(seats + 0x200 * i + 0x84 + 4 * s) = 0x1FFFF;
        at<int>(wheels + 1024 * i + 0x94) = 4; at<u8>(engineOf(i) + 0xEC) = 1; at<float>(engineOf(i) + 0x70) = 6000 / 9.5492965855f; at<float>(engineOf(i) + 0x74) = 800 / 9.5492965855f; at<float>(engineOf(i) + 0x34) = 80;
    }
}
static void car(int i, u64 model, float idle, float limit, int w) { at<u64>(at<uintptr_t>(vehicles[i] + 0x20) + 0x60) = model; at<float>(engineOf(i) + 0x74) = idle / 9.5492965855f; at<float>(engineOf(i) + 0x70) = limit / 9.5492965855f; at<int>(wheels + 1024 * i + 0x94) = w; }
static std::atomic<int> inCar{-1};
static void sit(int i, int seat = 0) {
    for (int c = 0; c < 8; c++) for (int s = 0; s < 16; s++) at<u32>(seats + 0x200 * c + 0x84 + 4 * s) = 0x1FFFF;
    if (i < 0) { at<u32>(doing + 0x10) = 0; at<uintptr_t>(doing + 0x898) = 0; } else { at<uintptr_t>(doing + 0x898) = vehicles[i]; at<u32>(doing + 0x10) = 0x21; at<u32>(seats + 0x200 * i + 0x84 + 4 * seat) = 0x4A0000 | 3; }
    inCar = i;
}
// ---- the game's functions the mod calls or sits between ----
static float peakFull = 500, peakOff = 500; static std::atomic<int> stepRuns{}, flameRuns{}; static float flameLevel = 0;
static float fakeTorque(uintptr_t, float, float boost) { return boost > 0 ? peakFull : peakOff; }
static float brokenTorque(uintptr_t, float, float) { return *(volatile float*)8; }
static void fakeStep(uintptr_t, float* s, float) { stepRuns++; if (s[1] * 9.549f > 5900) s[0] = 0; }
static uintptr_t fakeFlame(uintptr_t, u64, uintptr_t, uintptr_t settings, u8) { flameRuns++; flameLevel = at<float>(settings + 0x150); return 77; }
static uintptr_t theSound; static uintptr_t fakeFind(uintptr_t handle) { return at<u64>(handle) ? theSound : 0; }
static void fakeUpdate(uintptr_t) {}
static float levelNow() { const u32 f = at<u32>(uintptr_t(G) + 0x764E82C) & 3; return ms::from_half(at<u16>(soundSettings + f * 0xA0 + 0x3AC)); }
static void soundWorld() {   // one engine sound object, for car 0
    const uintptr_t g = uintptr_t(G); soundObj = zero(0x600); const uintptr_t a = zero(0x80), c = zero(0x100), o = zero(0x100); at<uintptr_t>(soundObj + 0x10) = a; at<uintptr_t>(a + 0x40) = c; at<uintptr_t>(soundObj + 0x40) = c; at<uintptr_t>(c + 0xB0) = o; at<u32>(o + 0x9C) = carId(0);
    at<u64>(soundObj + 0x1D8) = 0x1234; theSound = zero(0x100); at<u16>(theSound + 0xD4) = 1; const uintptr_t all = zero(0x20000), pool = zero(0x4000); at<uintptr_t>(all + 0x8AC0) = pool; at<uintptr_t>(g + 0xAB73AA0) = all; at<u32>(g + 0xAB73A8C) = 0x1000; soundSettings = pool + 0x1000;
    for (int f = 0; f < 4; f++) at<u16>(soundSettings + f * 0xA0 + 0x3AC) = 0xC600;   // -6 dB
}
// ---- the game running: 60 pictures a second, two steps each ----
static std::atomic<bool> running{true}, paused{false}; static std::atomic<float> pedal{0}, revs{900};
static void gameThread() {
    while (running) {
        if (const int i = inCar; i >= 0 && !paused) {
            const auto step = (void (*)(uintptr_t, float*, float))called(R_STEP_CALL); float want = pedal > .5f ? 5950.f : 900.f; revs = revs + (want - revs) * .05f; at<float>(engineOf(i) + 0x34) = revs / 9.5492965855f;
            for (int k = 0; k < 2; k++) { float s[8] = {pedal, revs / 9.5492965855f}; step(engineOf(i), s, 1 / 120.f); }
        }
        if (!paused) { { auto& fr = at<u32>(uintptr_t(G) + 0x764E82C); fr = (fr + 1) & 3; } const auto up = called(0x8357F0); if (up != uintptr_t(G) + 0x8362A0) ((void (*)(uintptr_t))up)(soundObj); }
        Sleep(16);
    }
}
static int until(int s, int msec) { for (const u64 t = GetTickCount64(); GetTickCount64() - t < u64(msec);) { tick(); if (state == s) return 1; Sleep(15); } return 0; }
static void go(int msec) { for (const u64 t = GetTickCount64(); GetTickCount64() - t < u64(msec);) { tick(); Sleep(15); } }
int main(int argc, char** argv) {
    setvbuf(stdout, nullptr, _IONBF, 0); if (argc < 3 || !layOut(argv[1])) { printf("cannot lay out the game image\n"); return 2; }
    SetCurrentDirectoryA(argv[2]); wchar_t cwd[MAX_PATH]; GetCurrentDirectoryW(MAX_PATH, cwd); Folder = std::wstring(cwd) + L"\\"; DeleteFileW((Folder + L"brz_sound.log").c_str()); DeleteFileW((Folder + L"VehicleGarage.ini").c_str()); volume = 0;
    world(); soundWorld(); CK(findGame() == G); car(0, CAR_MODEL, 900, 7400, 4); car(1, 0x17e47fd641c94862ull, 900, 7000, 4);
    sit(1); go(300); CK(state == S_FOOT); CK(called(R_STEP_CALL) == uintptr_t(G) + R_STEP); CK(!voice);          // another car: nothing in the game is touched
    CK(listen()); CK(gameStep == uintptr_t(G) + R_STEP && gameFlame == uintptr_t(G) + R_FLAME);
    stub(0x8362A0, (void*)&fakeUpdate); gameStep = uintptr_t(&fakeStep); gameFlame = uintptr_t(&fakeFlame); CK(stock.hold(uintptr_t(G), 1)); stock.give_back(); stub(0x4DA31B0, (void*)&fakeFind);
    std::thread game(gameThread); sit(0);
    if (!until(S_ON, 6000)) printf("state %d (%s), device error %08lx\n", state, why, long(output.error.load())); CK(state == S_ON); CK(ms::stock_engine_held(carId(0)));
    pedal = 1; go(1500); { const auto& v = voice->stats(); printf("engine %s, blocks %llu, steps %llu, the game's own sound %.1f dB\n", ma::engines[CAR_ENGINE].name, (unsigned long long)v.blocks.load(), (unsigned long long)steps.load(), levelNow()); CK(v.blocks > 50); CK(steps > 100); CK(ma::engines[CAR_ENGINE].cylinders == 4); } CK(levelNow() < -40);
    paused = true; go(700); paused = false; go(500); CK(state == S_ON);
    pedal = 0; sit(1); go(700); CK(state == S_FOOT); CK(!ms::stock_engine_held(carId(0))); CK(levelNow() > -7);
    sit(0, 1); go(300); CK(state == S_FOOT);                                                                     // a passenger
    sit(0); CK(until(S_ON, 4000)); sit(-1); go(700); CK(state == S_FOOT); CK(levelNow() > -7);
    if (argc > 3 && CopyFileA(argv[3], "VehicleGarage.dll", FALSE)) {                                            // beside Garage: never both
        CK(LoadLibraryExW((Folder + L"VehicleGarage.dll").c_str(), nullptr, DONT_RESOLVE_DLL_REFERENCES) != nullptr); go(2100); sit(0); go(500); CK(state == S_GARAGE); CK(levelNow() > -7);
        { std::ofstream f("VehicleGarage.ini"); f << "engine_sounds = 0\n"; } go(2600); CK(state == S_ON); DeleteFileA("VehicleGarage.ini"); go(2600); CK(state == S_GARAGE); CK(levelNow() > -7);
    }
    running = false; game.join(); printf("%d good, %d bad\n", good, bad); fflush(stdout); TerminateProcess(GetCurrentProcess(), bad != 0);
}
