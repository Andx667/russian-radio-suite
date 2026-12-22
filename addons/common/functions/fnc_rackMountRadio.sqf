#include "..\script_component.hpp"
/*
 * Author: Andx
 * Mounts a radio in a RUSR rack: connects the rack's radio connector to the radio's vehicle connector, so the radio sends and receives through the rack's antenna, and puts it on vehicle power (radio state rackPower, see getBatteryCharge). ACRE2 rack interface; ACRE2 detaches it again on unmounting (fnc_rackUnmountRadio).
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
 * ["acre_rusr_r107_rack_id_1", "mountRadio", "acre_rusr_r107_id_1"] call rusr_common_fnc_rackMountRadio
 *
 * Public: No
 */

params ["_rackId", "", "_radioId", "", ["_remote", false, [false]]];

[_rackId, RACK_CONNECTOR_RADIO, _radioId, RADIO_CONNECTOR_RACK, call acre_main_fnc_fastHashCreate, false] call acre_sys_components_fnc_attachComplexComponent;
// A racked radio runs on vehicle power: store the battery charge up to now. Radio states are
// synced, so only the machine where the radio was mounted sets them.
if (!_remote) then {
    [_radioId] call FUNC(updateBattery);
    [_radioId, "setStateCritical", ["rackPower", 1]] call acre_sys_data_fnc_dataEvent;
};
