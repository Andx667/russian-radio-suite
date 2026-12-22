#include "gui_layout.hpp"

class RscPicture;
class RscText;
class EGVAR(common,LcdText);
class EGVAR(common,KeyArea);
class EGVAR(common,KeyPressed);
class EGVAR(common,Knob);
class EGVAR(common,RadioDialog);

// Positions come from gui_layout.hpp (fractions of the picture box, see common's
// script_radio.hpp). The region names are written out: the preprocessor doesn't expand
// pasted macro names.
#define LCD_BOX_X BOX_X
#define LCD_BOX_Y BOX_Y
#define LCD_BOX_W BOX_W
#define LCD_BOX_H BOX_H
#define LCD_DISPLAY_X GUI_DISPLAY_X
#define LCD_DISPLAY_Y GUI_DISPLAY_Y
#define LCD_DISPLAY_H GUI_DISPLAY_H
#define LCD_DISPLAY_W GUI_DISPLAY_W

// A colour screen, not an LCD: white text in a plain font on blue
class GVAR(ScreenText): EGVAR(common,LcdText) {
    font = "RobotoCondensed";
    colorText[] = {0.95, 0.95, 1, 1};
};

class GVAR(RadioDialog): EGVAR(common,RadioDialog) {
    rusr_keys[] = GUI_KEYS;
    // Soft keys as labelled on the screen (MENU enters the menu, EXIT leaves it), the arrows step
    // through the channels on the home page and turn the menu pages in the menu, call (green) is
    // enter, end (red) deletes the last typed digit, the number keys type (see common's menuKey)
    rusr_keyActions[] = {
        {"menu", "menu", ""}, {"up", "up", ""}, {"exit", "home", ""},
        {"call", "enter", ""}, {"down", "down", ""}, {"end", "clear", ""},
        {"1", "", "1"}, {"2", "", "2"}, {"3", "", "3"},
        {"4", "", "4"}, {"5", "", "5"}, {"6", "", "6"},
        {"7", "", "7"}, {"8", "", "8"}, {"9", "", "9"},
        {"star", "", ""}, {"0", "", "0"}, {"hash", "", ""}
    };
    // The battery doesn't show in the window: its button puts the fullest spare in
    rusr_batteryButton = "swap";
    class controlsBackground {
        class Radio: RscPicture {
            idc = -1;
            text = QPATHTOF(data\ui\rusr_r187p1_gui_ca.paa);
            x = QUOTE(BOX_X);
            y = QUOTE(BOX_Y);
            w = QUOTE(BOX_W);
            h = QUOTE(BOX_H);
        };
        // The screen while the radio is off; the blue screen below covers it while on
        class ScreenOff: RscText {
            idc = -1;
            text = "";
            colorBackground[] = {0.02, 0.03, 0.05, 1};
            LCD_POS(0,0,1,1);
        };
    };

    class controls {
        // Backlit screen and its top bar, shown while the radio is on; one pair per layout, as
        // renderGui shows a control only on its own (rusr_page)
        class Screen: GVAR(ScreenText) {
            colorBackground[] = {0.1, 0.18, 0.45, 1};
            LCD_POS(0,0,1,1);
        };
        class ScreenBar: Screen {
            colorBackground[] = {0.16, 0.28, 0.62, 1};
            LCD_POS(0,0,1,0.11);
        };
        class MenuScreen: Screen {rusr_page = "menu";};
        class MenuScreenBar: ScreenBar {rusr_page = "menu";};

        // Home page: channel and RX/TX in the top bar, the frequency large, then modulation,
        // squelch tone, transmit power and own number
        class LcdChannel: GVAR(ScreenText) {LCD_POS(0.04,0.01,0.5,0.09); rusr_field = "channel2"; rusr_format = "CH %1";};
        class LcdRxTx: GVAR(ScreenText) {LCD_POS(0.5,0.01,0.46,0.09); style = 1; rusr_field = "rxtx";};
        class LcdFrequency: GVAR(ScreenText) {LCD_POS(0.02,0.2,0.96,0.17); style = 2; rusr_field = "frequency";};
        class LcdUnit: GVAR(ScreenText) {LCD_POS(0.02,0.37,0.96,0.08); style = 2; text = "MHz";};
        class LcdModulation: GVAR(ScreenText) {LCD_POS(0.04,0.52,0.45,0.08); rusr_field = "modulation";};
        class LcdPower: GVAR(ScreenText) {LCD_POS(0.5,0.52,0.46,0.08); style = 1; rusr_field = "power";};
        class LcdSquelch: GVAR(ScreenText) {LCD_POS(0.04,0.62,0.6,0.08); rusr_field = "squelch"; rusr_format = "CTCSS %1";};
        class LcdSignal: GVAR(ScreenText) {LCD_POS(0.5,0.62,0.46,0.08); style = 1; rusr_field = "signal"; rusr_format = "SIG %1";};
        class LcdOwn: GVAR(ScreenText) {LCD_POS(0.04,0.72,0.92,0.08); rusr_field = "own"; rusr_format = "ID %1";};
        // Soft key label above the left soft key, which enters the menu
        class LcdMenu: GVAR(ScreenText) {LCD_POS(0.04,0.89,0.45,0.09); text = "MENU";};

        // Menu pages: title and page number, a large line, a small line and a hint
        class MenuTitle: GVAR(ScreenText) {LCD_POS(0.04,0.01,0.6,0.09); rusr_page = "menu"; rusr_field = "title";};
        class MenuNumber: MenuTitle {LCD_POS(0.6,0.01,0.36,0.09); style = 1; rusr_field = "number";};
        class MenuLine1: MenuTitle {LCD_POS(0.04,0.22,0.92,0.16); rusr_field = "line1";};
        class MenuLine2: MenuTitle {LCD_POS(0.04,0.42,0.92,0.09); rusr_field = "line2";};
        class MenuHint: MenuTitle {LCD_POS(0.04,0.66,0.92,0.08); rusr_field = "hint";};
        // Soft key label above the right soft key, which leaves the menu
        class MenuExit: MenuTitle {LCD_POS(0.5,0.89,0.46,0.09); style = 1; rusr_field = ""; text = "EXIT";};

        // Keys: the shade under the invisible key area over the keypad
        class KeyPressed: EGVAR(common,KeyPressed) {};
        class Keys: EGVAR(common,KeyArea) {
            x = QUOTE(BOX_X + GUI_KEYPAD_X * BOX_W);
            y = QUOTE(BOX_Y + GUI_KEYPAD_Y * BOX_H);
            w = QUOTE(GUI_KEYPAD_W * BOX_W);
            h = QUOTE(GUI_KEYPAD_H * BOX_H);
        };

        // Volume knob picture (one per position, set by renderGui) under its invisible button
        class VolumePicture: RscPicture {
            idc = IDC_VOLUME_PICTURE;
            text = QPATHTOF(data\ui\knobs\volume_4_ca.paa);
            x = QUOTE(BOX_X + GUI_VOLUME_X * BOX_W);
            y = QUOTE(BOX_Y + GUI_VOLUME_Y * BOX_H);
            w = QUOTE(GUI_VOLUME_W * BOX_W);
            h = QUOTE(GUI_VOLUME_H * BOX_H);
        };
        class VolumeKnob: EGVAR(common,Knob) {
            idc = IDC_VOLUME;
            x = QUOTE(BOX_X + GUI_VOLUME_X * BOX_W);
            y = QUOTE(BOX_Y + GUI_VOLUME_Y * BOX_H);
            w = QUOTE(GUI_VOLUME_W * BOX_W);
            h = QUOTE(GUI_VOLUME_H * BOX_H);
            onMouseButtonUp = QUOTE([ARR_2('volume',_this select 1)] call EFUNC(common,onKnob));
        };

        // The battery on the back doesn't show: the strip under the keypad puts the fullest spare battery in
        // (common's onBattery)
        class BatteryButton: EGVAR(common,Knob) {
            idc = IDC_BATTERY;
            x = QUOTE(BOX_X + 0.385 * BOX_W);
            y = QUOTE(BOX_Y + 0.915 * BOX_H);
            w = QUOTE(0.23 * BOX_W);
            h = QUOTE(0.065 * BOX_H);
            onMouseButtonUp = QUOTE(_this call EFUNC(common,onBattery));
        };
    };
};

#undef LCD_BOX_X
#undef LCD_BOX_Y
#undef LCD_BOX_W
#undef LCD_BOX_H
#undef LCD_DISPLAY_X
#undef LCD_DISPLAY_Y
#undef LCD_DISPLAY_W
#undef LCD_DISPLAY_H
