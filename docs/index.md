# Russian Radio Suite

**Russian Radio Suite** (RUSR) adds Russian radio models to ACRE2: the [R-187P1 Azart](r187p1.md) handheld, the [R-107](r107.md) and [R-105D](r105.md) manpacks and the [R-123M](r123m.md) vehicle radio. It works with ACRE2's own features, plus optional [batteries](#batteries).

Get it on the [Steam Workshop](https://steamcommunity.com/sharedfiles/filedetails/?id=3849568753). The project is entirely open-source and any contributions are welcome.

!!! info "Requirements"
    Russian Radio Suite requires [CBA_A3](https://github.com/CBATeam/CBA_A3/releases/latest) and [ACRE2](https://github.com/IDI-Systems/acre2/releases/latest). [ACE3](https://github.com/acemod/ACE3) is optional: ACRE2 uses it for the ground spike antenna's interaction and the racks of vehicles and radio stations.

## Features

- [R-187P1 Azart](r187p1.md) handheld (27-520 MHz, 4 W) as an ACRE2 radio, with a radio window like the real radio's: all 18 keys clickable, volume knob and colour screen
- [R-107](r107.md) (20-52 MHz) and [R-105D](r105.md) (36-46.1 MHz) manpacks, 1 W, as ACRE2 manpacks like the AN/PRC-77, with their frequency-setting knob and power switch in the radio window
- [R-123M](r123m.md) (20-51.5 MHz) vehicle radio, 20 W, with its preset selector, volume knob and frequency window in the radio window; only in vehicles (a rack for vehicle configs and missions to add) or as a radio station
- Radio stations: the R-107, R-105D and R-123M standing on the ground with the radio in an ACRE2 rack, for Eden and Zeus (used through ACE3's interaction menu); the racks also fit vehicles
- R-187P1 radio menu: channel select, frequency and CTCSS tone per channel (to talk to ACRE2's own radios), headset or loudspeaker, antenna and link status
- Four presets on separate frequencies, so missions can [give each side its own](r187p1.md#channels-and-sides), as ACRE2 does for its radios
- The R-187P1, R-107 and R-105D connect to ACRE2's ground spike antenna, like ACRE2's handhelds and AN/PRC-77
- Optional batteries for the R-187P1, R-107 and R-105D that drain while the radio is on, swapped in the radio window or with ACE3, off by default: see [Batteries](#batteries)
- Inventory items and placeable items for Eden and Zeus

## Batteries

Batteries are off by default: radios then never run empty, as ACRE2's own radios. Turn them on in the CBA settings (*Addon Options > Russian Radio Suite > Batteries*); the setting is global and needs a mission restart.

With batteries on:

- The R-187P1, R-107 and R-105D start with a full battery that drains while they are switched on, five times as fast while transmitting. An empty radio switches off (you get a notification) and stays off until it gets a battery with charge left. The R-123M runs on vehicle power and has no battery.
- Each radio has its own battery item (see the radio's page). A battery keeps its charge in inventories and on the ground, so a half-empty battery stays half empty.
- Swap batteries in the radio window with the battery button (see the radio's page), which puts in your fullest spare. With ACE3, also *Self interaction > Radios > (the radio) > Battery*, which lists every charge level you carry.
- The R-187P1's BAT menu page shows the charge and the time left.
- A radio in a rack (a radio station or a vehicle rack) runs on its power and charges its battery.

| Setting | Default | What it does |
| --- | --- | --- |
| Batteries | off | Turns batteries on (mission restart) |
| Charge time in a rack (hours) | 2 | How long a rack takes to charge an empty battery to full; 0: racks don't charge |
| (radio) battery life (hours) | per radio, about the real one's | How long a full battery lasts switched on and only receiving |

Battery life is counted in mission time. With accelerated time of day (`setTimeMultiplier`), batteries don't drain faster.
