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
    class GVAR(radioBase): GVAR(radioBase0) {
        isAcre = 1;
        rusr_isRadio = 1;
        rusr_dialog = "";
        rusr_transmitPower = 5000;
        rusr_frequencyMin = 30;
        rusr_frequencyMax = 512;
        rusr_volumeIsPower = 0;
        rusr_knobImages = "";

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
};
