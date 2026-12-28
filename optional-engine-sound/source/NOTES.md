# Engine sound for one add-on car
`brz_sound.dll` plays a turbo boxer four with a sport exhaust for the BRZ Varis Kamikaze (inner name `subbrz`) and nothing else. No menu, no keys. Optional: without it the car has the game's own sound.
- Install: the DLL beside the car's DLL in the mods folder. Loudness: `brz_sound.ini` with the line `volume = 50` (0 to 100), optional.
- With zVipeer's Garage installed and its engine sounds on, this mod stays silent, so nothing is heard twice.
- Another car: change `src/car.h` (name, DLL name, model, engine) and the DLL's name in `build.cmd`.
- `out\test.exe <game exe> out\run <full path of VehicleGarage.dll>`: 26 checks, 25 s. Log in the game: `brz_sound.log`.
