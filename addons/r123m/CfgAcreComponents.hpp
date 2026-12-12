class CfgAcreComponents {
    class ACRE_BaseAntenna;
    class EGVAR(common,radioBase);
    class EGVAR(common,rackBase);

    // Values from the real radio where ACRE2 has a parameter for them (Wikipedia):
    // 20-51.5 MHz, 20 W.
    class RADIO_CLASS: EGVAR(common,radioBase) {
        name = CSTRING(DisplayName);
        isPackRadio = 1;
        isDeployable = 0;

        // Receiver: no published figures, so the same as the mod's other VHF sets (ACRE2's AN/PRC-77)
        sinadRating = -118;
        sensitivityMin = -118;
        sensitivityMax = -50;

        connectors[] = {
            {"Antenna", CONNECTOR_TNC},
            {"Audio/Data", CONNECTOR_U_283},
            {"Vehicle", CONNECTOR_RUSR_RACK}
        };
        defaultComponents[] = {
            {0, QGVAR(antenna)}
        };

        rusr_dialog = QGVAR(RadioDialog);
        rusr_knobImages = QPATHTOF(data\ui\knobs\%1_%2_ca.paa);
        rusr_transmitPower = 20000;
        rusr_frequencyMin = 20;
        rusr_frequencyMax = 51.5;
        rusr_volumeIsPower = 1;
    };

    // The whip of a set carried in a backpack, as on the mod's manpacks (the real set only uses
    // its vehicle's antenna, which is the rack's below). Gain: ACRE2's AT-271 fishpole of the PRC-77.
    class GVAR(antenna): ACRE_BaseAntenna {
        name = CSTRING(Antenna_DisplayName);
        shortName = "R123M";
        connector = CONNECTOR_TNC;
        height = 1.5;
        binaryGainFile = "\idi\acre\addons\sys_antenna\binary\AT-271_gain.aba";
        compatibleRadios[] = {QUOTE(RADIO_CLASS)};
    };

    // The station's rack, also for vehicles, with ACRE2's vehicle whip (as on its VRC-110): the
    // mounted radio transmits through it
    class RACK_CLASS: EGVAR(common,rackBase) {
        name = CSTRING(Rack_DisplayName);
        connectors[] = {
            {"Antenna", CONNECTOR_BNC},
            {"Radio", CONNECTOR_RUSR_RACK}
        };
        defaultComponents[] = {
            {0, "ACRE_270CM_VEH_BNC"}
        };
        rusr_radios[] = {QUOTE(RADIO_CLASS)};
    };

    // ACRE2's ground spike antenna (VHF30108, with or without mast) takes the radio, as it takes
    // ACRE2's AN/PRC-77: both are TNC like its antenna connector
    class ACRE_243CM_VHF_TNC: ACRE_BaseAntenna {
        compatibleRadios[] += {QUOTE(RADIO_CLASS)};
    };
    class ACRE_643CM_VHF_TNC: ACRE_BaseAntenna {
        compatibleRadios[] += {QUOTE(RADIO_CLASS)};
    };
};
