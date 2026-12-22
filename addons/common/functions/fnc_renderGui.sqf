#include "..\script_component.hpp"
/*
 * Author: Andx
 * Updates the radio dialog: LCD (layout and fields of the current menu page, see menuHome), knob
 * positions, knob tooltips, and the battery picture and its button.
 *
 * Arguments:
 * 0: Radio dialog <DISPLAY> (default: the open radio dialog)
 *
 * Return Value:
 * None
 *
 * Example:
 * [findDisplay 17300] call rusr_common_fnc_renderGui
 *
 * Public: No
 */

params [["_display", findDisplay IDD_RADIO, [displayNull]]];

if (isNull _display) exitWith {};

private _radioId = GVAR(currentRadioId);
private _on = ([_radioId, "getOnOffState"] call acre_sys_data_fnc_dataEvent) == 1;
// The power switch's position: on with an empty battery, while the radio itself is off
private _switchedOn = ([_radioId, "getState", "radioOn"] call acre_sys_data_fnc_dataEvent) == 1;
private _channel = [_radioId, "getCurrentChannel"] call acre_sys_data_fnc_dataEvent;
private _volume = [_radioId, "getState", "volume"] call acre_sys_data_fnc_dataEvent;

// The dialog's LCD controls, looked up once per dialog (openGui clears the list)
if (GVAR(lcdControls) isEqualTo []) then {
    private _dialog = configFile >> getText (GVAR(currentGuiConfig) >> "rusr_dialog") >> "controls";
    {
        private _config = _dialog >> ctrlClassName _x;
        if (getNumber (_config >> "rusr_lcd") == 1) then {
            private _format = getText (_config >> "rusr_format");
            GVAR(lcdControls) pushBack [_x, getText (_config >> "rusr_page"), getText (_config >> "rusr_field"), [_format, "%1"] select (_format == ""), getNumber (_config >> "rusr_segment")];
        };
    } forEach allControls _display;
};
// The home page has its own layout; the other pages share the menu layout
private _layout = ["menu", "home"] select (GVAR(menuPage) == "home");
private _fields = createHashMap;
if (_on) then {
    _fields = ["render"] call (GVAR(menuPages) get GVAR(menuPage));
    // The menu pages' position, without the home page
    private _pages = GVAR(menuOrder) - ["home"];
    _fields set ["number", format ["%1/%2", (_pages find GVAR(menuPage)) + 1, count _pages]];
    if (GVAR(menuMessage) != "") then {_fields set ["hint", GVAR(menuMessage)]};
};
{
    _x params ["_ctrl", "_page", "_field", "_format", "_segment"];
    private _shown = _on && {_page == _layout};
    _ctrl ctrlShow _shown;
    if (_shown && {_field != ""}) then {
        private _value = _fields getOrDefault [_field, ""];
        switch (true) do {
            case (_segment > 0): {_ctrl ctrlShow (_value >= _segment)};
            case (ctrlType _ctrl == 8): {_ctrl progressSetPosition _value}; // CT_PROGRESS
            default {_ctrl ctrlSetText format [_format, _value]};
        };
    };
} forEach GVAR(lcdControls);

// ACRE2's own tooltip texts, so they read (and translate) like on its radios
(_display displayCtrl IDC_CHANNEL) ctrlSetTooltip format ["%1: %2", localize "STR_ACRE_sys_radio_ui_CurrentChannel", _channel + 1];
(_display displayCtrl IDC_VOLUME) ctrlSetTooltip format ["%1: %2%3", localize "STR_ACRE_sys_radio_ui_CurrentVolume", round (_volume * 100), "%"];
// Battery picture (a battery that shows, like M3TR's MR3000P; no RUSR radio): shown while a battery
// is in; changeBattery runs it while animating. The battery button (onBattery) takes the battery
// out or puts the fullest carried one in.
private _batteryButton = _display displayCtrl IDC_BATTERY;
if (!isNull _batteryButton) then {
    private _charge = [_radioId, "getState", "batteryCharge"] call acre_sys_data_fnc_dataEvent;
    if !(GVAR(batteryAnimating)) then {
        (_display displayCtrl IDC_BATTERY_PICTURE) ctrlShow (_charge >= 0);
    };
    private _clickable = GVAR(batteries) && {_radioId in ([acre_player] call FUNC(getCarriedRadios))};
    _batteryButton ctrlShow _clickable;
    if (!_clickable) exitWith {};
    private _battery = getText (([_radioId] call FUNC(getRadioConfig)) >> "rusr_battery");
    private _counts = ((magazinesAmmo acre_player) select {(_x select 0) == _battery}) apply {_x select 1};
    private _slot = getText (configFile >> getText (GVAR(currentGuiConfig) >> "rusr_dialog") >> "rusr_batteryButton") == "slot";
    _batteryButton ctrlSetTooltip (switch (true) do {
        case (_slot && {_charge >= 0}): {format [LLSTRING(RemoveBattery), floor (_charge * 100), "%"]};
        case (_counts isEqualTo []): {LLSTRING(NoSpareBattery)};
        case (_charge >= 0): {format [LLSTRING(SwapBattery), selectMax _counts, "%"]};
        default {format [LLSTRING(InsertBattery), selectMax _counts, "%"]};
    });
};
// Knob pictures, one per position (tools/build_models.py gui step); displayCtrl returns null for
// knobs a radio doesn't have.
private _knobImages = getText (GVAR(currentGuiConfig) >> "rusr_knobImages");
if (_knobImages != "") then {
    private _volumePosition = [round (_volume / VOLUME_STEP), parseNumber _switchedOn] select (getNumber (GVAR(currentGuiConfig) >> "rusr_powerSwitch") == 1);
    {
        _x params ["_idc", "_knob", "_position"];
        (_display displayCtrl _idc) ctrlSetText format [_knobImages, _knob, _position];
    } forEach [
        [IDC_CHANNEL_PICTURE, "channel", _channel],
        [IDC_VOLUME_PICTURE, "volume", _volumePosition]
    ];
};
