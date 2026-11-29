class CfgWeapons {
    class CBA_MiscItem_ItemInfo;
    class ACRE_BaseRadio;

    // ACRE2 radio. The matching CfgAcreComponents class has the same name.
    class RADIO_CLASS: ACRE_BaseRadio {
        author = AUTHOR;
        scope = 2;
        scopeCurator = 2;
        displayName = CSTRING(DisplayName);
        useActionTitle = CSTRING(DisplayName);
        descriptionShort = CSTRING(DescriptionShort);
        model = QPATHTOF(data\rusr_r105.p3d);
        picture = QPATHTOF(data\ui\rusr_r105_ca.paa);
        class ItemInfo: CBA_MiscItem_ItemInfo {
            // As ACRE2's AN/PRC-77; backpack only, like it
            mass = 120;
            allowedSlots[] = {901};
            scope = 0;
        };
        class Library {
            libTextDesc = CSTRING(DisplayName);
        };
    };

    RUSR_RADIO_IDS(ACRE_RUSR_R105D)
};
