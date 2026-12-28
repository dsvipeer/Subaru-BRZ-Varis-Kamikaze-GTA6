// SPDX-License-Identifier: GPL-3.0-or-later
// The one car this mod is for. Another car needs only another copy of this file.
#pragma once
#define CAR_NAME   "Subaru BRZ Varis Kamikaze"
#define CAR_FILE   L"brz_sound"                             // the DLL's name, for its log
constexpr unsigned long long CAR_MODEL = 0x9fc2c5e0d3dad54bull;    // the add-on's inner name, "subbrz"
constexpr auto CAR_ENGINE  = motorsport::audio::boxer4;     // turbo boxer four, as in the real car
constexpr auto CAR_EXHAUST = motorsport::audio::Exhaust(2); // 0 as built, 1 quiet, 2 sport, 3 straight pipe
constexpr auto CAR_BOOST   = motorsport::audio::Boost(0);   // 0 the engine's own turbo
constexpr int  CAR_VOLUME  = 50;                            // as loud as zVipeer's Garage plays; brz_sound.ini with "volume = 0..100" changes it
