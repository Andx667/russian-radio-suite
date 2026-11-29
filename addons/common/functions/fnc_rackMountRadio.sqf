#include "..\script_component.hpp"
/*
 * Author: Andx
 * Mounts a radio in a RUSR rack: connects the rack's radio connector to the radio's vehicle connector, so the radio sends and receives through the rack's antenna. ACRE2 rack interface; ACRE2 detaches it again on unmounting.
 *
 * Arguments:
 * 0: Rack ID <STRING>
 * 1: Event name <STRING>
 * 2: Radio ID <STRING>
 *
 * Return Value:
 * None
 *
 * Example:
 * ["acre_rusr_r107_rack_id_1", "mountRadio", "acre_rusr_r107_id_1"] call rusr_common_fnc_rackMountRadio
 *
 * Public: No
 */

params ["_rackId", "", "_radioId"];

[_rackId, RACK_CONNECTOR_RADIO, _radioId, RADIO_CONNECTOR_RACK, call acre_main_fnc_fastHashCreate, false] call acre_sys_components_fnc_attachComplexComponent;
