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
        // ACE3 arsenal stats, shown by ACRE2's ace_interact: band in Hz (as in
        // CfgAcreComponents.hpp), power in mW, range as text like ACRE2's own radios
        acre_arsenalStats_frequencyMin = 27e6;
        acre_arsenalStats_frequencyMax = 520e6;
        acre_arsenalStats_transmitPower = 4000;
        acre_arsenalStats_effectiveRange = "5-7km (3-5km)";
        acre_arsenalStats_externalSpeaker = 1;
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
