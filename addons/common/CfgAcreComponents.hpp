class CfgAcreComponents {
    class ACRE_BaseRadio;
    class ACRE_BaseRack;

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
    //   rusr_antenna         - its own antenna (item and ACRE2 antenna component of the same
    //                         name, also its default component on connector 0)
    //   rusr_knobImages      - format string for its knob pictures, %1 knob, %2 position
    //   rusr_battery         - its battery (CfgMagazines, round count = charge in percent)
    //   rusr_batteryLife     - battery life in hours while on, default of its CBA setting
    //   rusr_batteryTransmitFactor - how many times faster transmitting drains the battery
    //   rusr_gpsBuiltIn      - 1 if its GPS always has a fix (GPS menu page)
    //   rusr_gpsAntenna      - the GPS antenna item its GPS needs for a fix, "" for none; in a
    //                         rack it uses the vehicle antenna's GPS
    class GVAR(radioBase): GVAR(radioBase0) {
        isAcre = 1;
        rusr_isRadio = 1;
        rusr_dialog = "";
        rusr_transmitPower = 5000;
        rusr_frequencyMin = 30;
        rusr_frequencyMax = 512;
        rusr_volumeIsPower = 0;
        rusr_knobImages = "";
        rusr_antenna = "";
        rusr_battery = "";
        rusr_batteryLife = 10;
        rusr_batteryTransmitFactor = 1;
        rusr_gpsBuiltIn = 0;
        rusr_gpsAntenna = "";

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

    // Base of every RUSR vehicle rack. State, initialisation and antenna handling are ACRE2's own
    // rack functions (as its VRC racks use them); mounting is ours. A rack inherits this and sets
    // its name, connectors[] ({"Antenna", ...}, {"Radio", CONNECTOR_RUSR_RACK}), default antenna and
    // a class rusr_radios with one class per radio it takes, named after the radio, holding:
    //   transmitPower   - transmit power in mW of that radio while mounted
    //   rusr_dialog      - optional window for that radio while mounted (default: its own)
    //   rusr_knobImages  - knob pictures of that window, like the radios'
    class GVAR(rackBase0): ACRE_BaseRack {
        class Interfaces;
    };

    class GVAR(rackBase): GVAR(rackBase0) {
        rusr_isRack = 1;
        class rusr_radios {};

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

                initializeComponent = "acre_sys_rack_fnc_initializeRack";

                attachComponent = "acre_sys_rack_fnc_attachComponent";
                // ACRE2's system handler does the detaching; an empty entry skips the rack-specific
                // call instead of logging a "not defined" warning on every unmount
                detachComponent = "";
                mountableRadio = QFUNC(rackMountableRadio);
                mountRadio = QFUNC(rackMountRadio);
                unmountRadio = QFUNC(rackUnmountRadio);
            };
        };
    };
};
