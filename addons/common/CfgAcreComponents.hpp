class CfgAcreComponents {
    class ACRE_BaseRadio;

    // Intermediate class so Interfaces below can inherit ACRE_BaseRadio's fallback entries
    class GVAR(radioBase0): ACRE_BaseRadio {
        class Interfaces;
    };

    // Base of every RUSR radio: wires ACRE2's interfaces to the common functions. A radio
    // inherits this and sets its name, receiver, connectors, default antenna and:
    //   rusr_dialog          - its dialog class (see RscRadioDialog.hpp)
    //   rusr_transmitPower   - transmit power in mW, for its presets
    //   rusr_frequencyMin/Max - its band in MHz, for frequencies entered on the FREQ menu page
    //   rusr_volumeIsPower   - 1 if turning the volume to zero switches the radio off
    //   rusr_powerSwitch     - 1 if the volume knob is a power switch instead: a click switches
    //                          the radio on or off, the volume stays as it is
    //   rusr_battery         - its battery item (CfgMagazines, count = 100: the charge in percent),
    //                          "" for a radio without (default), which ignores batteries
    //   rusr_batteryLife     - hours a full battery lasts switched on (default for its setting)
    //   rusr_batteryTransmitFactor - how many times faster transmitting drains the battery
    class GVAR(radioBase): GVAR(radioBase0) {
        isAcre = 1;
        rusr_isRadio = 1;
        rusr_dialog = "";
        rusr_transmitPower = 5000;
        rusr_frequencyMin = 30;
        rusr_frequencyMax = 512;
        rusr_volumeIsPower = 0;
        rusr_powerSwitch = 0;
        rusr_knobImages = "";
        rusr_battery = "";
        rusr_batteryLife = 12;
        rusr_batteryTransmitFactor = 5;

        class InterfaceClasses {
            CfgAcreDataInterface = "DefaultRadioInterface";
            CfgAcreInteractInterface = "DefaultRadioInterface";
            CfgAcreTransmissionInterface = "DefaultRadioInterface";
            CfgAcrePhysicalInterface = "DefaultRadioInterface";
        };

        class Interfaces: Interfaces {
            class CfgAcreDataInterface {
                initializeComponent = QFUNC(initializeRadio);

                getState = QFUNC(getState);
                setState = QFUNC(setState);
                setStateCritical = QFUNC(setState);
                getStates = QFUNC(getStates);

                getVolume = QFUNC(getVolume);
                setVolume = QFUNC(setVolume);
                getSpatial = QFUNC(getSpatial);
                setSpatial = QFUNC(setSpatial);
                getOnOffState = QFUNC(getOnOffState);
                setOnOffState = QFUNC(setOnOffState);

                getCurrentChannel = QFUNC(getCurrentChannel);
                setCurrentChannel = QFUNC(setCurrentChannel);
                getChannelData = QFUNC(getChannelData);
                getCurrentChannelData = QFUNC(getCurrentChannelData);
                setChannelData = QFUNC(setChannelData);

                getChannelDescription = QFUNC(getChannelDescription);
                getListInfo = QFUNC(getChannelDescription);

                isExternalAudio = QFUNC(isExternalAudio);
                getExternalAudioPosition = QFUNC(getExternalAudioPosition);
            };

            class CfgAcrePhysicalInterface {
                getExternalAudioPosition = QFUNC(getExternalAudioPosition);
            };

            class CfgAcreTransmissionInterface {
                handleBeginTransmission = QFUNC(handleBeginTransmission);
                handleEndTransmission = QFUNC(handleEndTransmission);
                handleSignalData = QFUNC(handleSignalData);
                handleMultipleTransmissions = QFUNC(handleMultipleTransmissions);
                handlePTTDown = QFUNC(handlePTTDown);
                handlePTTUp = QFUNC(handlePTTUp);
            };

            class CfgAcreInteractInterface {
                openGui = QFUNC(openGui);
                closeGui = QFUNC(closeGui);
            };
        };
    };

    class ACRE_BaseRack;

    // Base of every RUSR rack, like ACRE2's VRC-64 for its PRC-77. State, initialisation and the
    // antenna are ACRE2's rack functions, as its own racks use them; checking and mounting a radio
    // is ours. A rack inherits this and sets its name, connectors[] ({"Antenna", ...},
    // {"Radio", CONNECTOR_RUSR_RACK}), its antenna in defaultComponents[] and:
    //   rusr_radios[]   - the radios it takes (classnames)
    //   rusr_radioFixed - 1 if its radio can't be taken out, whatever the vehicle's rack entry says
    class GVAR(rackBase0): ACRE_BaseRack {
        class Interfaces;
    };

    class GVAR(rackBase): GVAR(rackBase0) {
        rusr_radios[] = {};
        rusr_radioFixed = 0;

        class InterfaceClasses {
            CfgAcreDataInterface = "DefaultRackInterface";
            CfgAcreInteractInterface = "DefaultRadioInterface";
            CfgAcreTransmissionInterface = "DefaultRadioInterface";
            CfgAcrePhysicalInterface = "DefaultRadioInterface";
        };

        class Interfaces: Interfaces {
            class CfgAcreDataInterface {
                getState = "acre_sys_rack_fnc_getState";
                setState = "acre_sys_rack_fnc_setState";
                handleComponentMessage = "acre_sys_data_fnc_noApiSystemFunction";

                // ACRE2's initializeRack, with the rack's own defaultComponents[] (its antenna) when
                // the vehicle's rack entry gives none
                initializeComponent = QFUNC(rackInitialize);

                attachComponent = "acre_sys_rack_fnc_attachComponent";
                // ACRE2's rack code detaches the radio itself; an empty entry skips the rack-specific
                // call instead of logging a "not defined" warning on every unmount
                detachComponent = "";
                // Puts the radio back on its battery
                unmountRadio = QFUNC(rackUnmountRadio);
                mountableRadio = QFUNC(rackMountableRadio);
                mountRadio = QFUNC(rackMountRadio);
            };
        };
    };
};
