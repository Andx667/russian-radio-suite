# Russian Radio Suite

<p align="center">
    <img src="./img/banner.jpg" alt="Russian Radio Suite">
</p>

<p align="center">
    <a href="https://github.com/Andx667/russian-radio-suite/issues">
        <img src="https://img.shields.io/github/issues-raw/Andx667/russian-radio-suite.svg?style=flat-square&label=Issues" alt="Russian Radio Suite Issues">
    </a>
    <a href="https://steamcommunity.com/sharedfiles/filedetails/?id=3849568753">
        <img src="https://img.shields.io/steam/downloads/3849568753.svg?style=flat-square&label=Downloads" alt="Russian Radio Suite Downloads">
    </a>
    <a href="https://github.com/Andx667/russian-radio-suite/blob/main/LICENSE">
        <img src="https://img.shields.io/badge/License-GPL--3.0-blue?style=flat-square" alt="Russian Radio Suite License">
    </a>
    <br>
    <img src="https://img.shields.io/github/actions/workflow/status/Andx667/russian-radio-suite/check.yml?style=flat-square&label=Check" alt="Check">
    <img src="https://img.shields.io/github/actions/workflow/status/Andx667/russian-radio-suite/validate.yml?style=flat-square&label=Validate" alt="Validate">
</p>

__Requires__ [CBA_A3](https://github.com/CBATeam/CBA_A3) and [ACRE2](https://github.com/IDI-Systems/acre2). [ACE3](https://github.com/acemod/ACE3) is optional: ACRE2 uses it for the ground spike antenna's interaction and the racks of vehicles and radio stations.

__Russian Radio Suite__ (RUSR) adds Russian radio models to ACRE2: the R-187P1 Azart handheld, the R-107 and R-105D manpacks and the R-123M vehicle radio. It works with ACRE2's own features, plus optional batteries (off by default).

The project is entirely __open-source__ and any contributions are welcome.

Radio Matrix: <https://radio.andx.eu>  
Documentation: <https://andx667.github.io/russian-radio-suite/>  
Steam Workshop: <https://steamcommunity.com/sharedfiles/filedetails/?id=3849568753>  
Discord: <https://discord.gg/ag4v6kxYAa>  

## Features

- R-187P1 Azart handheld (27-520 MHz, 4 W) as an ACRE2 radio, with a radio window like the real radio's: all 18 keys clickable, volume knob and colour screen
- R-107 (20-52 MHz) and R-105D (36-46.1 MHz) manpacks, 1 W, as ACRE2 manpacks like the AN/PRC-77, with their frequency-setting knob and power switch in the radio window
- R-123M (20-51.5 MHz) vehicle radio, 20 W, with its preset selector, volume knob and frequency window in the radio window; only in vehicles (a rack for vehicle configs and missions to add) or as a radio station
- Radio stations: the R-107, R-105D and R-123M standing on the ground with the radio in an ACRE2 rack, for Eden and Zeus (used through ACE3's interaction menu); the racks also fit vehicles
- R-187P1 radio menu: channel select, frequency and CTCSS tone per channel (to talk to ACRE2's own radios), headset or loudspeaker, antenna and link status
- Four presets on separate frequencies, so missions can give each side its own, as ACRE2 does for its radios
- The R-187P1, R-107 and R-105D connect to ACRE2's ground spike antenna, like ACRE2's handhelds and AN/PRC-77
- Inventory items and placeable items for Eden and Zeus

## Contributing

For new contributors, see the [Contributing Setup & Guidelines](./.github/CONTRIBUTING.md). The models are built from the Blender sources in `assets/` with `tools/build_models.py`, the promo images with `tools/promo/build_promo.py` (see [assets/README.md](./assets/README.md)).

## Credits

- R-187P1 Azart: [R-187P1 Azart - Handheald Combat Radio](https://sketchfab.com/3d-models/r-187p1-azart-handheald-combat-radio-70225bd7152645f689593ac423bbbf6b) by Unreal Nick, licensed [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
- R-107: [sovet radio](https://sketchfab.com/3d-models/sovet-radio-f162a09363f949b6b46d10ef53e78acf) by Protdj, licensed [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
- R-105D: [r-105](https://sketchfab.com/3d-models/r-105-7578495be5474dd99ccdc4495453274d) by ya.babuin777, licensed [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
- R-123M: [R- 123M | BTR- 70 Radiostation](https://sketchfab.com/3d-models/none-28cce6edcb134438b884afb2dc5c5f76) by CATholic, licensed [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
- The shared radio code and model pipeline are based on [M3TR Radio Suite](https://github.com/Andx667/m3tr-radio-suite)

## License

Russian Radio Suite is licensed under the [GNU General Public License v3.0](./LICENSE), like ACRE2. The models and textures are based on assets licensed CC BY 4.0, see [Credits](#credits).
