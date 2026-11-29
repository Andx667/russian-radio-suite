#include "..\script_component.hpp"
/*
 * Author: Andx
 * Fits an antenna from a unit's inventory to one of its RUSR radios. An antenna already fitted goes back to the unit. Any RUSR antenna fits any RUSR radio. Run where the unit is local.
 *
 * Arguments:
 * 0: Radio ID <STRING>
 * 1: Unit <OBJECT>
 * 2: Antenna item, also its ACRE2 component <STRING>
 *
 * Return Value:
 * Fitted <BOOL>
 *
 * Example:
 * ["acre_rusr_r159_id_1", player, "rusr_r159_antenna"] call rusr_common_fnc_attachAntenna
 *
 * Public: No
 */

params ["_radioId", "_unit", "_antenna"];

if !(_antenna in (items _unit)) exitWith {false};
// The cable of ACRE2's ground spike antenna is on the antenna connector
private _groundSpike = [_radioId, "getState", "externalAntennaConnected"] call acre_sys_data_fnc_dataEvent;
if (!isNil "_groundSpike" && {_groundSpike select 0}) exitWith {false};

private _old = [_radioId, "getState", "antenna"] call acre_sys_data_fnc_dataEvent;
_unit removeItem _antenna;
if (!isNil "_old" && {_old != ""}) then {
    [_unit, _old] call FUNC(giveItem);
};

[_radioId, 0, _antenna, call acre_main_fnc_fastHashCreate, true] call acre_sys_components_fnc_attachSimpleComponent;
[_radioId, "setState", ["antenna", _antenna]] call acre_sys_data_fnc_dataEvent;
true
