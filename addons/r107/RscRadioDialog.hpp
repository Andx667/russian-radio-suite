#include "gui_layout.hpp"

class RscPicture;
class EGVAR(common,LcdText);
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

// The frequency dial behind its window: dark print on the white scale
class GVAR(DialText): EGVAR(common,LcdText) {
    font = "RobotoCondensedBold";
    colorText[] = {0.08, 0.08, 0.08, 1};
};

class GVAR(RadioDialog): EGVAR(common,RadioDialog) {
    // The battery doesn't show in the window: its button puts the fullest spare in
    rusr_batteryButton = "swap";
    class controlsBackground {
        class Radio: RscPicture {
            idc = -1;
            text = QPATHTOF(data\ui\rusr_r107_gui_ca.paa);
            x = QUOTE(BOX_X);
            y = QUOTE(BOX_Y);
            w = QUOTE(BOX_W);
            h = QUOTE(BOX_H);
        };
    };

    class controls {
        // The dial window shows the channel's frequency while the radio is on (no keypad, so only
        // the home page)
        class DialFrequency: GVAR(DialText) {LCD_POS(0.05,0.3,0.9,0.28); style = 2; rusr_field = "frequency";};
        class DialChannel: GVAR(DialText) {LCD_POS(0.05,0.6,0.9,0.16); style = 2; rusr_field = "channel2"; rusr_format = "CH %1";};

        // Frequency-setting knob (channel) and power switch (volume and power): pictures (one per
        // position, set by renderGui) under their invisible buttons
        class ChannelPicture: RscPicture {
            idc = IDC_CHANNEL_PICTURE;
            text = QPATHTOF(data\ui\knobs\channel_0_ca.paa);
            x = QUOTE(BOX_X + GUI_CHANNEL_X * BOX_W);
            y = QUOTE(BOX_Y + GUI_CHANNEL_Y * BOX_H);
            w = QUOTE(GUI_CHANNEL_W * BOX_W);
            h = QUOTE(GUI_CHANNEL_H * BOX_H);
        };
        class ChannelKnob: EGVAR(common,Knob) {
            idc = IDC_CHANNEL;
            x = QUOTE(BOX_X + GUI_CHANNEL_X * BOX_W);
            y = QUOTE(BOX_Y + GUI_CHANNEL_Y * BOX_H);
            w = QUOTE(GUI_CHANNEL_W * BOX_W);
            h = QUOTE(GUI_CHANNEL_H * BOX_H);
            onMouseButtonUp = QUOTE([ARR_2('channel',_this select 1)] call EFUNC(common,onKnob));
        };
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

        // The batteries are inside: the plate with the sign puts the fullest spare pair in
        // (common's onBattery)
        class BatteryButton: EGVAR(common,Knob) {
            idc = IDC_BATTERY;
            x = QUOTE(BOX_X + 0.29 * BOX_W);
            y = QUOTE(BOX_Y + 0.57 * BOX_H);
            w = QUOTE(0.24 * BOX_W);
            h = QUOTE(0.32 * BOX_H);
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
