class CfgAcreComponents {
    class ACRE_BaseAntenna;
    class EGVAR(common,radioBase);
    class EGVAR(common,rackBase);

    // Values from the real radio where ACRE2 has a parameter for them (radiomuseum.org):
    // 20-52 MHz, 1 W.
    class RADIO_CLASS: EGVAR(common,radioBase) {
        name = CSTRING(DisplayName);
        isPackRadio = 1;
        isDeployable = 0;

        // Receiver: no published figures, so those of ACRE2's AN/PRC-77 (a VHF manpack of the same era)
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
        rusr_transmitPower = 1000;
        rusr_frequencyMin = 20;
        rusr_frequencyMax = 52;
        // The volume knob is the power switch: a click switches the radio on or off
        rusr_powerSwitch = 1;
    };

    // The radio's whip, fixed like ACRE2's PRC-77 antenna (the model has none yet). Gain: ACRE2's
    // AT-271 fishpole of the PRC-77, ACRE2's nearest VHF manpack whip.
    class GVAR(antenna): ACRE_BaseAntenna {
        name = CSTRING(Antenna_DisplayName);
        shortName = "R-107";
        connector = CONNECTOR_TNC;
        height = 1.5;
        binaryGainFile = "\idi\acre\addons\sys_antenna\binary\AT-271_gain.aba";
        compatibleRadios[] = {QUOTE(RADIO_CLASS)};
    };

    // The station's rack. The mounted radio keeps its own whip, as ACRE2's radios do in its racks:
    // ACRE2 attaches a rack's antennas only from the vehicle's AcreRacks entry or
    // acre_api_fnc_addRackToVehicle's components, not from defaultComponents[] here, and finds a
    // mounted radio's antenna through the rack
    class RACK_CLASS: EGVAR(common,rackBase) {
        name = CSTRING(Rack_DisplayName);
        connectors[] = {
            {"Antenna", CONNECTOR_TNC},
            {"Radio", CONNECTOR_RUSR_RACK}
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
