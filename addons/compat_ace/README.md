# rusr_compat_ace

Loaded only with ACE3 (`skipWhenMissingDependencies`).

ACE3 support: the interaction node the radio stations need, and swapping radio batteries through the ACE3 interaction menu. The battery logic itself (charge, drain, settings, empty radios switching off) is in `rusr_common`; this is the player side, copied from Western Radio Suite's `wrs_compat_ace`. Without ACE3, batteries still drain if enabled and are swapped only in the radio windows (`rusr_common_fnc_onBattery`).

- Gives the stations (`rusr_common_stationBase`) the ACE interaction node `ACE_MainActions`. ACRE2 adds its Racks menu there (`acre_sys_rack_fnc_initActionVehicle`), and plain props (ThingX) don't have it. ACRE2's racks are used only through ACE's interaction menu, so without ACE3 a station's radio can't be used; that is ACRE2's requirement.
- An object action on the player at `["ACE_SelfActions", "ACRE_Interact", <radio ID>]` for each carried RUSR radio (`rusr_common_fnc_getCarriedRadios`), added on CBA's `loadout` and `unit` player events, never removed (ACE has no public function for that), and hidden while the radio isn't carried.
- Only while batteries are enabled (`rusr_common_batteries`): the player events are added after `CBA_settingsInitialized`, and the setting needs a mission restart to change.
- A modifier function shows the charge in the entry's name.
- `fnc_batteryActions`: *Remove battery* for the battery in the radio, and *Insert* / *Swap to* for each charge level of the radio's own battery (`rusr_battery`) the player carries. The work is done by `rusr_common_fnc_removeBattery` and `rusr_common_fnc_insertBattery`, run through `rusr_common_fnc_changeBattery`. The ACE3 entries are the way to pick a battery with a given charge; a click in the window always puts in the fullest.
