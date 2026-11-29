#include "..\script_component.hpp"
/*
 * Author: Andx
 * Returns the CfgAcreComponents class of a radio, from its unique ID (a CfgWeapons class).
 * Cached per ID, because reception asks for it many times a second.
 *
 * Arguments:
 * 0: Radio ID <STRING>
 *
 * Return Value:
 * Radio component config <CONFIG>
 *
 * Example:
 * ["acre_rusr_r159_id_1"] call rusr_common_fnc_getRadioConfig
 *
 * Public: No
 */

params ["_radioId"];

GVAR(radioConfigs) getOrDefaultCall [_radioId, {
    configFile >> "CfgAcreComponents" >> getText (configFile >> "CfgWeapons" >> _radioId >> "acre_baseClass")
}, true]
