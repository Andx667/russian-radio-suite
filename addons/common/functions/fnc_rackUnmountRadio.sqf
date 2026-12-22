#include "..\script_component.hpp"
/*
 * Author: Andx
 * Unmounts a radio from a RUSR rack: puts it back on its own battery. ACRE2 rack interface;
 * ACRE2 has already detached the radio.
 *
 * Arguments:
 * 0: Rack ID <STRING>
 * 1: Event name <STRING>
 * 2: Radio ID <STRING>
 * 3: Rack data <HASH>
 * 4: Event came from another machine <BOOL> (default: false)
 *
 * Return Value:
 * None
 *
 * Example:
 * ["acre_rusr_r107_rack_id_1", "unmountRadio", "acre_rusr_r107_id_1"] call rusr_common_fnc_rackUnmountRadio
 *
 * Public: No
 */

params ["", "", "_radioId", "", ["_remote", false, [false]]];

// ACRE2 runs this event on every machine; radio states are synced, so only the machine where
// the radio was unmounted sets them. The charge is stored first, with the rack's charging.
if (_remote) exitWith {};
[_radioId] call FUNC(updateBattery);
[_radioId, "setStateCritical", ["rackPower", 0]] call acre_sys_data_fnc_dataEvent;
