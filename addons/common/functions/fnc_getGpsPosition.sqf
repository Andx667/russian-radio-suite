#include "..\script_component.hpp"
/*
 * Author: Andx
 * The position a radio's GPS reports: its own GPS is built in (rusr_gpsBuiltIn), its GPS antenna
 * is plugged in (attachGpsAntenna), or it is in a rack and uses the vehicle antenna's GPS, as the
 * real manpacks do. Otherwise it has no fix. The position is the radio's object: its carrier or the
 * vehicle.
 *
 * Arguments:
 * 0: Radio ID <STRING>
 *
 * Return Value:
 * Position ASL, [] without a fix <ARRAY>
 *
 * Example:
 * ["acre_rusr_r159_id_1"] call rusr_common_fnc_getGpsPosition
 *
 * Public: No
 */

params ["_radioId"];

private _config = [_radioId] call FUNC(getRadioConfig);
private _fix = getNumber (_config >> "rusr_gpsBuiltIn") == 1 || {
    private _attached = [_radioId, "getState", "gpsAntenna"] call acre_sys_data_fnc_dataEvent;
    !isNil "_attached" && {_attached != ""}
} || {
    private _rackPower = [_radioId, "getState", "rackPower"] call acre_sys_data_fnc_dataEvent;
    !isNil "_rackPower" && {_rackPower > 0}
};
if (!_fix) exitWith {[]};

private _object = [_radioId] call acre_sys_radio_fnc_getRadioObject;
if (isNull _object) exitWith {[]};
getPosASL _object
