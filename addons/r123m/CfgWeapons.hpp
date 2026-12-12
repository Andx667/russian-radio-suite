class CfgWeapons {
    class CBA_MiscItem_ItemInfo;
    class ACRE_BaseRadio;

    // ACRE2 radio. The matching CfgAcreComponents class has the same name. ACRE2 needs the item for
    // the radio in a rack, but it isn't for carrying: hidden from the arsenals, Eden and Zeus.
    class RADIO_CLASS: ACRE_BaseRadio {
        author = AUTHOR;
        scope = 1;
        scopeCurator = 0;
        displayName = CSTRING(DisplayName);
        useActionTitle = CSTRING(DisplayName);
        descriptionShort = CSTRING(DescriptionShort);
        model = QPATHTOF(data\rusr_r123m.p3d);
        picture = QPATHTOF(data\ui\rusr_r123m_ca.paa);
        class ItemInfo: CBA_MiscItem_ItemInfo {
            mass = 120;
            scope = 0;
        };
        class Library {
            libTextDesc = CSTRING(DisplayName);
        };
    };

    RUSR_RADIO_IDS(ACRE_RUSR_R123M)
};
