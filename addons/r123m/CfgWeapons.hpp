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
        model = QPATHTOF(data\rusr_r123m.p3d);
        picture = QPATHTOF(data\ui\rusr_r123m_ca.paa);
        // ACE3 arsenal stats, shown by ACRE2's ace_interact: band in Hz (as in
        // CfgAcreComponents.hpp), power in mW, range as text like ACRE2's own radios
        acre_arsenalStats_frequencyMin = 20e6;
        acre_arsenalStats_frequencyMax = 51.5e6;
        acre_arsenalStats_transmitPower = 20000;
        acre_arsenalStats_effectiveRange = "20+km (10-20km)";
        acre_arsenalStats_externalSpeaker = 1;
        class ItemInfo: CBA_MiscItem_ItemInfo {
            // As ACRE2's AN/PRC-117F, its 20 W radio for backpacks and vehicle racks; backpack only, like it
            mass = 120;
            allowedSlots[] = {901};
            scope = 0;
        };
        class Library {
            libTextDesc = CSTRING(DisplayName);
        };
    };

    RUSR_RADIO_IDS(ACRE_RUSR_R123M)
};
