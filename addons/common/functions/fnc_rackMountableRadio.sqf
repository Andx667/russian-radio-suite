#include "..\script_component.hpp"
/*
 * Author: Andx
 * Returns whether a radio can be mounted in a RUSR rack: the rack is empty and lists the radio in its rusr_radios[]. ACRE2 rack interface.
 *
 * Arguments:
 * 0: Rack ID <STRING>
 * 1: Event name <STRING>
 * 2: Radio ID, or a radio class when a rack is set up with its radio already mounted <STRING>
 *
 * Return Value:
 * Mountable <BOOL>
 *
 * Example:
 * ["acre_rusr_r107_rack_id_1", "mountableRadio", "acre_rusr_r107_id_1"] call rusr_common_fnc_rackMountableRadio
 *
 * Public: No
 */

params ["_rackId", "", "_radioId"];

if (([_rackId] call acre_sys_rack_fnc_getMountedRadio) != "") exitWith {false};

private _baseClass = getText (configFile >> "CfgWeapons" >> _radioId >> "acre_baseClass");
if (_baseClass == "") then {_baseClass = _radioId};

private _radios = getArray (([_rackId] call FUNC(getRadioConfig)) >> "rusr_radios") apply {toLowerANSI _x};
(toLowerANSI _baseClass) in _radios
