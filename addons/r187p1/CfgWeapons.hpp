class CfgWeapons {
    class CBA_MiscItem;
    class CBA_MiscItem_ItemInfo;

    // Plain inventory item for now; becomes the ACRE2 radio (parent ACRE_BaseRadio) later
    class RADIO_CLASS: CBA_MiscItem {
        author = AUTHOR;
        scope = 2;
        scopeCurator = 2;
        displayName = CSTRING(DisplayName);
        descriptionShort = CSTRING(DescriptionShort);
        model = QPATHTOF(data\rusr_r187p1.p3d);
        picture = QPATHTOF(data\ui\rusr_r187p1_ca.paa);
        class ItemInfo: CBA_MiscItem_ItemInfo {
            // As ACRE2's handhelds
            mass = 8;
        };
    };
};
