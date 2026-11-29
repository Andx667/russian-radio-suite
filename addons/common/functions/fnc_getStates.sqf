#include "..\script_component.hpp"
/*
 * Author: Andx
 * Returns all named states. RUSR radios keep no extra states. ACRE2 radio interface.
 *
 * Arguments:
 * 0: Radio ID <STRING>
 * 1: Event name <STRING>
 * 2: Event data <ANY>
 * 3: Radio data <HASH>
 *
 * Return Value:
 * States <ARRAY>
 *
 * Example:
 * ["acre_rusr_r159_id_1", "getStates", nil, _radioData] call rusr_common_fnc_getStates
 *
 * Public: No
 */

[]
