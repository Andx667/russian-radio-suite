class CfgVehicles {
    class Item_Base_F;
    class ACRE_BaseRack;
    class EGVAR(common,stationBase);

    // The radio lying on the ground, to place in Eden or Zeus and pick up
    class GVAR(item): Item_Base_F {
        author = AUTHOR;
        scope = 2;
        scopeCurator = 2;
        displayName = CSTRING(DisplayName);
        vehicleClass = "Items";
        editorCategory = "EdCat_Equipment";
        editorSubcategory = "EdSubcat_InventoryItems";
        class TransportItems {
            class RADIO_CLASS {
                name = QUOTE(RADIO_CLASS);
                count = 1;
            };
        };
    };

    // ACRE2 creates one of these per rack in play, as for its own racks
    // ACRE2's Racks menu shows "<rack name> (<this displayName>)", e.g. "Dash (AN/VRC-103)"
    class RACK_CLASS: ACRE_BaseRack {
        displayName = CSTRING(Rack_DisplayName);
    };
    RUSR_RADIO_IDS(ACRE_RUSR_R105D_RACK)

    // The set standing on the ground with its lid open, its radio in a rack that players use from
    // outside (ACE interaction, Racks) within ACRE2's 10 m
    class GVAR(station): EGVAR(common,stationBase) {
        scope = 2;
        scopeCurator = 2;
        displayName = CSTRING(Station_DisplayName);
        model = QPATHTOF(data\rusr_r105_station.p3d);
        class AcreRacks {
            class Rack_1 {
                displayName = CSTRING(DisplayName);
                // ACRE2 allows five characters
                shortName = "R105D";
                componentName = QUOTE(RACK_CLASS);
                allowedPositions[] = {"external"};
                mountedRadio = QUOTE(RADIO_CLASS);
                isRadioRemovable = 0;
                intercom[] = {};
            };
        };
    };
};
