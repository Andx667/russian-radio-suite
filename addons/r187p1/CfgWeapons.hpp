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
        model = QPATHTOF(data\rusr_r187p1.p3d);
        picture = QPATHTOF(data\ui\rusr_r187p1_ca.paa);
        class ItemInfo: CBA_MiscItem_ItemInfo {
            // As ACRE2's handhelds
            mass = 8;
            scope = 0;
        };
        class Library {
            libTextDesc = CSTRING(DisplayName);
        };
    };

    RUSR_RADIO_IDS(ACRE_RUSR_R187P1)
};
