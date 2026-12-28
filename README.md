# Subaru BRZ Varis Kamikaze – add-on car for GTA VI

A new car of its own for GTA VI single player. It does not replace any car of the game.

**Download:** get the zip from the [latest release](https://github.com/dsvipeer/Subaru-BRZ-Varis-Kamikaze-GTA6/releases/latest).

## Preview
[![Driving the BRZ](preview/drive.gif)](https://github.com/dsvipeer/Subaru-BRZ-Varis-Kamikaze-GTA6/raw/main/preview/brz.mp4)

Click the preview for the full video (no sound).

![The BRZ from the front, in daylight](preview/front.jpg)

![The BRZ from the side](preview/side.jpg)

![The BRZ from behind, against the sun](preview/rear.jpg)

![Open door, seats and dashboard](preview/interior.jpg)

![The BRZ from behind at sunset](preview/sunset_left.jpg)

![The BRZ at the harbour at sunset](preview/sunset_right.jpg)

![The BRZ from the front at dusk](preview/dusk.jpg)

## Features
- Black by default and takes the game's paint colours; the lettering and the carbon parts stay
- Full interior with working dials
- Working headlights, tail lights, brake lights, turn signals and white reversing lights
- Detailed engine under the hood
- Hood, trunk and doors open, wipers and windows work
- Crash damage
- Optional engine sound: a turbo boxer for this car only, no menu

## You need
- GTA VI build 1.0.2.1
- The VODKA or LarpMoreBetter launcher
- [s21carloader](https://github.com/Parricidium/s21carloader/releases) 1.3 or newer
- Any mod menu with a vehicle spawner that supports add-on vehicles, or the optional spawn menu below

Single player / offline only. Made and tested on VODKA; other setups have different mods and may behave differently.

## Install
1. Close the game and install s21carloader if you do not have it yet.
2. Copy the `mods` folder of the download into your launcher's folder, let it merge and replace files when asked.
3. In the launcher's Mods tab, check that `0-zvipeer-cars`, `s21carloader` and `subbrz` are on, then start the game. The first start takes a little longer.

`0-zvipeer-cars.dll` finds your game folder and gets the cars that are on ready. All my cars share this one file. To update, copy the `mods` folder over the old one.

| | |
|---|---|
| Vehicle code | `0x9FC2C5E0D3DAD54B` |
| Name | `subbrz` |

## With my other cars
This download holds only this car, and it works together with my other cars. Copy their `mods` folders in any order.

s21carloader has limited room: when not all cars that are on fit, the ones that fit are loaded and `mods/zvipeer-cars.log` names the rest. My [Gol G4](https://github.com/dsvipeer/VW-Gol-G4-GTA6) and the Golf Mk5 of my [Fast and Furious Pack](https://github.com/dsvipeer/zVipeers-Fast-and-Furious-Pack-GTA6) do not fit together.

## Optional engine sound (beta)
Without it the car has the game's own engine sound. To use it, copy `brz_sound.dll` and `brz_sound.ini` from `optional-engine-sound` into the `mods` folder. The volume is in `brz_sound.ini`, from 0 to 100.

## Optional spawn menu (beta)
For when your mod menu does not list the car. It needs [VISE](https://github.com/letilav0/VISE) 0.7.1 or newer with its Luau plugin.

1. Copy the `scripts` folder from `optional-spawner` into your launcher's folder, next to `vise.ini`.
2. Press the **apostrophe** key ('), or open the **BRZ** app on the in-game phone.
3. Choose **Spawn**.

Key already used by another mod? Change it in `scripts/lib/subbrz_config.luau`. The file lists every key with its name and code.

## Remove
Sell the car first if you own it or parked it in a garage, and save. Otherwise that save can stop on a black screen until the car is put back. Then delete `mods/subbrz.dll` and the `mods/subbrz` folder, and `brz_sound.dll` and `brz_sound.ini` if you use the engine sound.

If you have no other car of mine, delete `mods/0-zvipeer-cars.dll` too.

Does it not show up? `mods/zvipeer-cars.log` says why in plain words. More help, and the instructions in Portuguese, are in [README.txt](README.txt).

## Re-uploading
Please do not re-upload this mod to other websites, in full or in part, and do not sell it or put it behind paid links. Share the link to this page instead. Videos and screenshots are welcome.

The GTA VI conversion, texts, pictures and spawn menu are by zVipeer. The original 3D models belong to their authors.

The optional engine sound is free software under the GPL-3.0 (see its folder); this notice is not about it.

## Credits
Subaru BRZ tS Varis Kamikaze for Assetto Corsa by Daiki Naruse (car model from CSR Racing 2, converted by GM25; tow hook by Sanguine3DX)

Engine sound: built on [motorsport_mod](https://github.com/voidlab5/motorsport_mod) by voidlab5 (GPL-3.0)
