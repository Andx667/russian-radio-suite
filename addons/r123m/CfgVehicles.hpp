class CfgVehicles {
    class ACRE_BaseRack;
    class EGVAR(common,stationBase);

    // ACRE2 creates one of these per rack in play, as for its own racks
    // ACRE2's Racks menu shows "<rack name> (<this displayName>)", e.g. "Dash (AN/VRC-103)"
    class RACK_CLASS: ACRE_BaseRack {
        displayName = CSTRING(Rack_DisplayName);
    };
    RUSR_RADIO_IDS(ACRE_RUSR_R123M_RACK)

    // The set standing on the ground, its radio in a rack that players use from
    // outside (ACE interaction, Racks) within ACRE2's 10 m
    class GVAR(station): EGVAR(common,stationBase) {
        scope = 2;
        scopeCurator = 2;
        displayName = CSTRING(Station_DisplayName);
        model = QPATHTOF(data\rusr_r123m.p3d);
        class AcreRacks {
            class Rack_1 {
                displayName = CSTRING(DisplayName);
                // ACRE2 allows five characters
                shortName = "R123M";
                componentName = QUOTE(RACK_CLASS);
                allowedPositions[] = {"external"};
                mountedRadio = QUOTE(RADIO_CLASS);
                isRadioRemovable = 0;
                intercom[] = {};
            };
        };
    };
};
