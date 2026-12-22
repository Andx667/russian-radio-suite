# rusr_common

The ACRE2 radio implementation shared by all RUSR radios. A radio addon only adds its config, model and radio window picture.

This addon started as a copy of M3TR Radio Suite's `m3trs_common` (version 1.0.0), renamed to `rusr`; the two mods don't depend on each other. It has been cut down to what ACRE2's own radios do: the mod adds Russian radio models, not new radio features. Swappable antennas, GPS, the M3TR's receive-only mode and the M3TR's rack windows were removed for that reason. Batteries were removed too and came back later on players' request, off by default (see *Batteries*), ported from Western Radio Suite's `wrs_common` (itself from Civilian Radio Suite and M3TR Radio Suite), without the boot sequence; with them came the M3TR's rack power, to run and charge a mounted radio. Racks themselves stay, cut down to what ACRE2's VRC-64 does for its PRC-77: they hold the manpacks in their radio stations. Where this README names the MR3000P or the M3TR manpacks, it describes how M3TR Radio Suite uses a feature, as an example.

## How it works

### Adding a radio

1. Item (`CfgWeapons`): a class inheriting `ACRE_BaseRadio`, plus `RUSR_RADIO_IDS(<class>)` from `main/script_radio_ids.hpp` for the 512 unique ID classes ACRE2 swaps in when a radio is handed out. ACRE2 builds the ID names with `format ["%1_id_%2", ...]`, so that naming is fixed.
2. The classname has to start with `ACRE` (we use `ACRE_RUSR_<RADIO>`): ACRE2 ignores every other inventory item when looking for radios (`acre_sys_core_fnc_getGear`, `acre_sys_server_fnc_masterIdTracker`). A radio without the prefix never gets an ID, and nothing errors.
3. ACRE2 component (`CfgAcreComponents`): a class of the same name inheriting `rusr_common_radioBase`, which wires every interface to the functions here. The radio sets `name`, `isPackRadio`, receiver (`sinadRating`, `sensitivityMin/Max`), `connectors[]`, `defaultComponents[]` (its antenna on connector 0, an ACRE2 antenna component) and:
   - `rusr_dialog`: its dialog class
   - `rusr_transmitPower`: transmit power in mW for its presets
   - `rusr_frequencyMin` / `rusr_frequencyMax`: its band in MHz, for the FREQ menu page
   - `rusr_volumeIsPower`: 1 if volume all the way down switches the radio off (radios without a power switch)
   - `rusr_powerSwitch`: 1 if the volume knob is a two-position power switch (the manpacks): any click switches the radio on or off and the volume keeps its value, so the radio comes back at the volume it had. The switch shows knob picture 0 when off and 1 when on.
   - `rusr_knobImages`: format string for its knob pictures (`%1` knob, `%2` position), usually `QPATHTOF(data\ui\knobs\%1_%2_ca.paa)`
4. Dialog: inherits `rusr_common_RadioDialog`, with a picture, LCD controls (`rusr_common_LcdText`, `LcdSegment`, `LcdBar`, placed with `LCD_POS`), `rusr_common_Knob` controls and the key area (`rusr_common_KeyArea`, `KeyPressed`, `rusr_keys[] = GUI_KEYS`), all placed from the radio's generated `gui_layout.hpp`. All radio dialogs share the IDD and IDCs in `script_radio.hpp` (`IDC_CHANNEL`, `IDC_VOLUME`, ...); a radio only adds the controls it has.

`XEH_preInit` registers the presets of every `CfgAcreComponents` class with `rusr_isRadio = 1`, so radio addons need no scripts.

### Radio data and presets

- ACRE2 calls the interface functions with `[radioId, event, eventData, radioData]` and syncs `radioData` between machines itself; the functions only read and write that hash.
- Radio data: `channels` (array of channel hashes copied from the preset), `currentChannel` (from 0), `volume` (knob position 0-1; `getVolume` returns its cube as the gain), `radioOn` (0/1) and ACRE2's own `ACRE_INTERNAL_RADIOSPATIALIZATION`, which ACRE2 reads by name.
- Presets (`fnc_registerPresets`): all radios share one channel plan (`script_component.hpp`), so a handheld and a manpack are in the same net by default. The four presets `default` to `default4` are on separate frequencies, so missions can give each side its own preset with `acre_api_fnc_setPreset`, as ACRE2's `setupMission` does for its own radios. Each channel hash holds every key ACRE2's signal code reads (`mode`, `frequencyTX/RX`, `power`, `modulation`, `encryption`, `TEK`, `trafficRate`, `syncLength`, `CTCSSTx/Rx`, `squelch`), so `getChannelData` returns the stored hash unless the FREQ or TONE page changed the channel.
- `setChannelData` is a no-op. Presets can be changed with ACRE2's `acre_api_fnc_setPresetChannelField` before radios are created, because `initializeRadio` copies the channels from the preset and the channel keys are ACRE2's standard field names.
- `fnc_getRadioConfig` maps a radio or rack ID (CfgWeapons, or CfgVehicles for a rack) to its `CfgAcreComponents` class and caches it, because reception reads the receiver sensitivity many times a second.

### Reception

`fnc_handleMultipleTransmissions`: the strongest compatible transmission wins (same modulation, same encryption and key, matching CTCSS tone if set). With ACRE2's interference setting on, it keeps `best / (best + others)` of its strength. Anything below the radio's `sensitivityMin` (plus the channel squelch) is dropped. `fnc_setReceiving` plays the squelch clicks when reception starts or stops.

### Radio window

`fnc_openGui` opens the radio's `rusr_dialog`; `fnc_renderGui` fills the LCD, turns the knobs and sets the tooltips; `fnc_onKnob` handles `channel` and `volume` clicks (left click up, right click down). While the window is open, a PFH runs `renderGui` every 0.25 s (`LCD_REFRESH_INTERVAL`), so reception, transmission and battery show live; it removes itself when the window closes.

**LCD.** The build takes the fixed reading baked into the texture off the window picture, and the dialog draws its own, laid out like the original's home screen (common's controls use Arma's `LCD14` segment font; a radio with a colour screen overrides font and colours). Controls with `rusr_lcd = 1` are hidden while the radio is off and shown only on their layout (`rusr_page`, `home` or `menu`). A control with an `rusr_field` shows that field of the current menu page: text controls through `rusr_format`, bars (`LcdBar`) as 0-1, segments (`rusr_segment = n`) while the value is at least n. Controls without a field are the radio's fixed markings. `renderGui` collects the LCD controls once per window.

**Keys and menu.** One invisible button (`IDC_KEYS`) covers the keypad (`GUI_KEYPAD`, around all keys); it must not overlap a knob, or it takes the knob's clicks. `fnc_onKey` finds the key under the mouse in the dialog's `rusr_keys[]` (`{name, x, y, w, h}`, fractions of the keypad region, generated by the build from the key objects), darkens it briefly (`IDC_KEY_PRESSED`) and clicks. While the radio is on, it looks the key up in the dialog's `rusr_keyActions[]` (`{key, action, digit}`) and passes action and digit to `fnc_menuKey`. So the radios differ only in config: keys can type digits, have an action (`menu`, `home`, `up`, `down`, `clear`, `enter`), or both; keys with both type only once something is typed, so they still turn pages. On the menu pages `up` / `down` turn pages; on the home page they change the channel.

`fnc_menuKey` gives the key to the current page first (`GVAR(menuPage)`, a function in `GVAR(menuPages)`); a page returns whether it used it. Otherwise `menu` enters the menu from the home page, `up` / `down` turn the menu pages (`GVAR(menuOrder)` without the home page, wrapping round) and `home` leaves the menu; `clear` with nothing typed does nothing. A page takes `["render"]` and returns the LCD fields as a hashmap, or `["key", action, digit]`. The home page uses the home layout; all other pages share the menu layout (`rusr_page = "menu"` controls: `title`, `number` (filled in by `renderGui`, the page's place among the menu pages, e.g. `1/6`), `line1`, `line2`, `hint`). `GVAR(menuInput)` holds typed digits (cleared on page change and when the window opens), `GVAR(menuMessage)` a one-off message shown as the hint until the next key. The LCD texts are the radio's own wording, not translated.

| Page | Function | Keys |
|---|---|---|
| HOME | `fnc_menuHome` | `up` / `down`: channel |
| CHAN | `fnc_menuChannel` | digits, `enter` switches channel, `clear` deletes a digit |
| FREQ | `fnc_menuFrequency` | six digits (`###.###` MHz), `enter` sets the current channel's frequency, `clear` deletes a digit |
| TONE | `fnc_menuTone` | four digits (`###.#` Hz) or `0` for off, `enter` sets the current channel's CTCSS tone (one of `CTCSS_TONES`), `clear` deletes a digit |
| AUDIO | `fnc_menuAudio` | `enter` switches between headset and loudspeaker: synced radio state `speaker`, read by `fnc_isExternalAudio` |
| ANT | `fnc_menuAntenna` | none: the radio's own antenna (its default component), or ACRE2's ground spike antenna while connected |
| BAT | `fnc_menuBattery` | none: charge and time left (see *Batteries*); left out for radios without a battery |
| LINK | `fnc_menuLink` | none: transmit power, received or last signal in dBm (`handleMultipleTransmissions` keeps it as scratch `signal`) |

**Frequencies and tones.** Like programming ACRE2's AN/PRC-152 or PRC-148 in play. FREQ only accepts frequencies in the radio's band (`rusr_frequencyMin` / `rusr_frequencyMax`, MHz), TONE only the standard CTCSS tones (`CTCSS_TONES`, stored as the list's own value so it compares equal with ACRE2's radios). Channel hashes can't be sent over the network, so the changes are the radio states `frequencies` (`[channel index, MHz]`) and `tones` (`[channel index, Hz]`, 0 = off), set with `setState`, so every machine and JIP get them. `fnc_applyChannelSettings` gives the channel a local copy with that frequency (TX and RX) and tone (`CTCSSTx` and `CTCSSRx`), cached per channel in scratch data. The cache must be an array (or ACRE2 hash): ACRE2's garbage collector deletes every ACRE2 hash it can't reach through `missionNamespace`, arrays and ACRE2 hashes, and it doesn't look inside a HashMap. Presets have no tone; ACRE2's own radios send and require 250.3 Hz by default, so talking to them needs that tone set on TONE. ACRE2's `setChannelData` stays unsupported.

**Battery button** (see *Batteries*). A battery button (`IDC_BATTERY`) calls `fnc_onBattery`; the dialog's `rusr_batteryButton` says what it does. No RUSR radio's window shows its battery, so every radio with one has a `"swap"` button, an invisible button over a part of the radio that is free of controls: it puts in the fullest spare the player carries, swapping the one in it, and clicks. It works while the radio is off, unlike the keys, so a dead radio can get a new battery; only with batteries enabled and for radios carried by `acre_player` (the unit whose window is open, also under Zeus remote control), and `renderGui` hides the button otherwise and sets its tooltip. `fnc_changeBattery` (called by the button and by `compat_ace`'s ACE3 actions) also supports the M3TR MR3000P's `"slot"` mode, a battery picture (`IDC_BATTERY_PICTURE`) that slides through `rusr_batteryFrames` frames; no RUSR radio uses it.

Knobs turn by swapping pictures: each knob has a picture control (`IDC_CHANNEL_PICTURE`, `IDC_VOLUME_PICTURE`) under its invisible button, and `renderGui` shows the frame for the current state: channel index or `round (volume / 0.2)`. The frames come from the `gui` step of `tools/build_models.py`, which also fixes the positions' angles. `renderGui` runs on every change from the window and on the LCD refresh, so changes made elsewhere (keybinds, API) show too.

### Antennas

Each radio has a fixed antenna, like ACRE2's handhelds: an ACRE2 antenna component (gain data is ACRE2's, referenced by path) as its default component on connector 0. ACRE2's ground spike antenna (VHF30108) works with a radio that is listed in its antenna classes' `compatibleRadios[]` (`ACRE_243CM_VHF_TNC`, `ACRE_643CM_VHF_TNC`); ACRE2 then attaches it to connector 0, sets the radio state `externalAntennaConnected` and puts the default antenna back when it is disconnected.

### Racks and stations

- A rack is a `CfgAcreComponents` class inheriting `rusr_common_rackBase` plus a `CfgVehicles` class of the same name (base `ACRE_BaseRack`) with `RUSR_RADIO_IDS`, named `ACRE_RUSR_<RADIO>_RACK`. It sets `connectors[]` (`{"Antenna", ...}`, `{"Radio", CONNECTOR_RUSR_RACK}` at index 1) and `rusr_radios[]`, the radio classes it takes. Its `defaultComponents[]` holds its antenna, ACRE2's vehicle whip `ACRE_270CM_VEH_BNC` on a BNC `Antenna` connector. ACRE2 attaches a rack's antennas only from the vehicle's `AcreRacks` entry (`defaultComponents[]`) or `acre_api_fnc_addRackToVehicle`'s components, never from the rack's own config, so `fnc_rackInitialize` hands ACRE2's `initializeRack` the rack's own `defaultComponents[]` when the entry gives none. Its `CfgVehicles` `displayName` is the second half of ACRE2's Racks menu entry, "<rack name> (<displayName>)" (ACRE2's "Dash (AN/VRC-103)"), so it names the rack, not the station.
- `rusr_radioFixed = 1` is for a radio that is never carried (the R-123M): `fnc_rackInitialize` then ignores the entry's `isRadioRemovable`, and ACRE2 offers neither mounting nor unmounting. Such a rack needs its radio from the start (`mountedRadio`), and the radio's item is hidden (`scope = 1`).
- A radio that fits a rack has a `{"Vehicle", CONNECTOR_RUSR_RACK}` connector at index 2. `CONNECTOR_RUSR_RACK` (101; M3TR Radio Suite 100, Russian Radio Suite 101, ER-315 Radio 102, Western Radio Suite 103: each mod has its own) is our own type: ACRE2 only connects equal types, so our radios and ACRE2's racks never mix.
- State and antenna handling are ACRE2's rack functions, wired in `rusr_common_rackBase` as ACRE2's VRC racks use them; initialisation is ACRE2's through `fnc_rackInitialize`. `fnc_rackMountableRadio` (rack empty, radio in `rusr_radios[]`) and `fnc_rackMountRadio` (connects the rack's radio connector to the radio and puts it on rack power, see *Batteries*; ACRE2 looks for a mounted radio's antennas through the rack (`acre_sys_components_fnc_findAntenna`), and takes the best signal of all of them, so the radio's own whip counts too) are ours; ACRE2 detaches the radio itself on unmounting and then calls `fnc_rackUnmountRadio` (back on its battery). A mounted radio keeps its own transmit power and window.
- Stations (`rusr_common_stationBase`, a ThingX) are objects with an `AcreRacks` class: one rack, position `"external"` (usable from outside within ACRE2's 10 m), radio mounted and not removable. ACRE2 sets up a vehicle's racks only when a player gets in, so `XEH_postInit` sets up every station on the server with `acre_api_fnc_initVehicleRacks` (public), once a player is in the mission (it hands the setup to a player; a dedicated server starts without). ACRE2 adds its Racks menu to the class's ACE `ACE_MainActions` node, which `compat_ace` gives the stations.

### Batteries

- **Settings** (`initSettings.inc.sqf`), opt-in:
  - `rusr_common_batteries` turns them on. It's global and needs a mission restart: radios in play keep their bookkeeping from the start.
  - `rusr_common_rackChargeTime`: hours a rack takes to charge an empty battery (default 2, 0 off).
  - Each radio with a battery gets its own battery life setting, `rusr_common_batteryLife_<radio class>`, in hours, with the radio's `rusr_batteryLife` as the default.
- **Radio config:** `rusr_battery` (its battery item), `rusr_batteryLife` (hours) and `rusr_batteryTransmitFactor` (how many times faster transmitting drains). A radio class without `rusr_battery` gets no `battery` state, no setting and no BAT page, and ignores batteries.
- **Battery items:** a battery item is a magazine (`CfgMagazines`, `count = 100`) whose round count is its charge in percent. So each battery keeps its own charge in inventories and containers, and Arma syncs it. To remove a magazine with a given round count, `insertBattery` uses `addMagazineAmmoCargo` with -1 on the container that holds it; `removeBattery` gives it back (`fnc_giveItem`, dropped at the unit's feet without room) rounded down, so taking a battery out and in never adds charge.
- **Charge, without ticking:**
  - Radio data `battery` holds `[item, charge 0-1, CBA_missionTime]`, with the item `""` when the battery is taken out. The charge is the one at that time.
  - `fnc_getBatteryCharge` works out the current charge: a radio that is on and has a battery drains `1 / life` per second; a radio in a rack (radio state `rackPower` 1) charges `1 / rackChargeTime` per hour instead. `getState "batteryCharge"` returns that charge (-1 without a battery), so other code doesn't need the radio data.
  - Counted in `CBA_missionTime`, so accelerated time of day doesn't drain faster.
- **Keeping machines in step:** ACRE2 replays data events on every machine, so the battery state is one value computed on the machine that changes it, sent with `setStateCritical`: ACRE2 holds plain `setState` changes back for up to 5 s, and other machines would mute a radio that just got a battery (ACRE2's receivers check the sender's radio with their own copy of its data) or miss a rack's power if the player who mounted it left meanwhile.
  - `fnc_updateBattery` stores the charge up to now before anything that changes how the battery drains: mounting and unmounting (`rackMountRadio`, `rackUnmountRadio`, which then set `rackPower`; ACRE2 detaches the radio before the unmount event, so the radio's rack connection can't tell those apart and the state is needed).
  - It also runs after PTT up (`handlePTTDown` keeps the start in scratch `PTTDownTime`), where it subtracts the transmission's extra drain: `rusr_batteryTransmitFactor - 1` times its length, none in a rack. `handlePTTUp` sends that drain with the CBA event `rusr_common_transmitDrain` to the machine of the radio's holder (`acre_sys_radio_fnc_getRadioObject`), which stores it: on a manpack used by someone else (ACRE2's external use) the transmitting machine's copy may not yet have the holder's last battery change, and writing the whole battery state from it would undo that change.
  - `setOnOffState` is itself an event that runs on every machine, so it updates the radio data directly.
- **Empty radios:** `getOnOffState` reports a switched-on radio as off while its charge is 0 or it has no battery, unless a rack powers it. So an empty radio goes off on every machine at the same time, without any network message, and it stays off until it gets a battery with charge left. The power switch stays where the player put it: `onKnob` toggles and `renderGui` draws the switch from the radio state `radioOn`, not `getOnOffState`, so an empty radio can still be switched off, and then stays off when it gets a battery.
- **Notification:** `fnc_checkBatteries` runs every 10 s (`BATTERY_CHECK_INTERVAL`) on clients while batteries are enabled. It notifies the player once when one of their radios (`acre_api_fnc_getCurrentRadioList`) runs empty while switched on.
- **BAT page:** `fnc_menuBattery` shows the charge and the time left switched on (not counting transmissions). It is in the default `rusr_menuPages[]`; `openGui` leaves it out for radios without a battery.
- **Swapping:** `fnc_insertBattery` and `fnc_removeBattery` swap the radio's battery with one from the unit's inventory, through `fnc_changeBattery` (see *Radio window*). The ACE3 actions are in `rusr_compat_ace`.

### ACRE2 internals used

ACRE2 has no public API for implementing radios; its own guide ("Creating New Radio") builds radios on these functions, all marked `Public: No`. This is a deliberate exception to the "public functions only" rule. Check them when updating ACRE2:

- `acre_sys_data_fnc_dataEvent`, `guiDataEvent`, `guiInteractEvent`, `getPresetData`, `registerRadioPreset`, `getScratchData`, `setScratchData`
- `acre_sys_radio_fnc_canOpenRadio`, `setRadioOpenState`, `canUnitTransmit`, `canUnitReceive`, `playRadioSound`, `getRadioObject`
- `acre_sys_sounds_fnc_loadSound`, `playSound`; `acre_main_fnc_fastHashCreate`, `fastHashCopy`
- Antennas: gain files under `\idi\acre\addons\sys_antenna\binary\`; the radio state `externalAntennaConnected`
- Racks: `acre_sys_rack_fnc_getMountedRadio`, and in config `getState`, `setState`, `attachComponent`, and `initializeRack` (called by `fnc_rackInitialize`); `acre_sys_components_fnc_attachComplexComponent`
- `acre_api_fnc_getCurrentRadioList` (public) for the battery notification
- Settings `acre_sys_core_defaultRadioVolume`, `fullDuplex`, `interference`

The code is our own implementation of that interface. ACRE2 and this mod are both GPL-3.0; code adapted from ACRE2 keeps its original author in the function header.

## Known limits

- Channels come from the preset; only frequency and tone can be changed in play (FREQ, TONE).
- No encryption.
