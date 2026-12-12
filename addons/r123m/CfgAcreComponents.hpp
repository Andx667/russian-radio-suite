class CfgAcreComponents {
    class EGVAR(common,radioBase);
    class EGVAR(common,rackBase);

    // Values from the real radio where ACRE2 has a parameter for them (Wikipedia):
    // 20-51.5 MHz, 20 W.
    class RADIO_CLASS: EGVAR(common,radioBase) {
        name = CSTRING(DisplayName);
        isPackRadio = 0;
        isDeployable = 0;

        // Receiver: no published figures, so the same as the mod's other VHF sets (ACRE2's AN/PRC-77)
        sinadRating = -118;
        sensitivityMin = -118;
        sensitivityMax = -50;

        connectors[] = {
            {"Antenna", CONNECTOR_BNC},
            {"Audio/Data", CONNECTOR_U_283},
            {"Vehicle", CONNECTOR_RUSR_RACK}
        };
        // The rack's antenna; the radio is only used there
        defaultComponents[] = {
            {0, "ACRE_270CM_VEH_BNC"}
        };

        rusr_dialog = QGVAR(RadioDialog);
        rusr_knobImages = QPATHTOF(data\ui\knobs\%1_%2_ca.paa);
        rusr_transmitPower = 20000;
        rusr_frequencyMin = 20;
        rusr_frequencyMax = 51.5;
        rusr_volumeIsPower = 1;
    };

    // The station's rack, also for vehicles, with ACRE2's vehicle whip (as on its VRC-110): the
    // mounted radio transmits through it and can't be taken out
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
        rusr_radioFixed = 1;
    };
};
