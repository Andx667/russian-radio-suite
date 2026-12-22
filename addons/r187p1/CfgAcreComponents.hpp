class CfgAcreComponents {
    class ACRE_BaseAntenna;
    class EGVAR(common,radioBase);

    // Values from the real radio where ACRE2 has a parameter for them (cryptomuseum.com, Wikipedia):
    // 27-520 MHz, up to 4 W.
    class RADIO_CLASS: EGVAR(common,radioBase) {
        name = CSTRING(DisplayName);
        isPackRadio = 0;
        isDeployable = 0;

        // Receiver: no published figures, so those of ACRE2's AN/PRC-148 (a VHF/UHF handheld)
        sinadRating = -116;
        sensitivityMin = -116;
        sensitivityMax = -50;

        connectors[] = {
            {"Antenna", CONNECTOR_TNC},
            {"Audio/Data", CONNECTOR_U_283}
        };
        defaultComponents[] = {
            {0, QGVAR(antenna)}
        };

        rusr_dialog = QGVAR(RadioDialog);
        rusr_battery = QGVAR(battery);
        // Battery life in hours while switched on (AB-8 Li-ion, 6-12 h: an estimate, see docs/research.md);
        // transmitting drains this many times faster
        rusr_batteryLife = 12;
        rusr_batteryTransmitFactor = 5;
        rusr_knobImages = QPATHTOF(data\ui\knobs\%1_%2_ca.paa);
        // Up to 4 W (by default the real radio sends with half and needs PTT pressed twice for full
        // power; here it always sends with 4 W)
        rusr_transmitPower = 4000;
        rusr_frequencyMin = 27;
        rusr_frequencyMax = 520;
        // The knob on top: volume, all the way down is off
        rusr_volumeIsPower = 1;
    };

    // The stub antenna on its TNC connector, fixed like ACRE2's handheld antennas. Gain: ACRE2's
    // SEM-52 short antenna, as for M3TR Radio Suite's MR3000P; ACRE2 has no gain data for a stub
    // this short.
    class GVAR(antenna): ACRE_BaseAntenna {
        name = CSTRING(Antenna_DisplayName);
        shortName = "R-187P1";
        connector = CONNECTOR_TNC;
        height = 0.06;
        binaryGainFile = "\idi\acre\addons\sys_antenna\binary\sem52_short_gain.aba";
        compatibleRadios[] = {QUOTE(RADIO_CLASS)};
    };

    // ACRE2's ground spike antenna (VHF30108, with or without mast) takes the radio, like ACRE2's
    // AN/PRC-148 and PRC-152: both are TNC like its antenna connector
    class ACRE_243CM_VHF_TNC: ACRE_BaseAntenna {
        compatibleRadios[] += {QUOTE(RADIO_CLASS)};
    };
    class ACRE_643CM_VHF_TNC: ACRE_BaseAntenna {
        compatibleRadios[] += {QUOTE(RADIO_CLASS)};
    };
};
