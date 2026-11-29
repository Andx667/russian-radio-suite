#include "script_component.hpp"

class CfgPatches {
    class ADDON {
        name = COMPONENT_NAME;
        author = AUTHOR;
        url = "https://github.com/Andx667/russian-radio-suite";
        requiredVersion = REQUIRED_VERSION;
        requiredAddons[] = {"rusr_main", "A3_Weapons_F"};
        units[] = {QGVAR(item)};
        weapons[] = {QUOTE(RADIO_CLASS)};
        VERSION_CONFIG;
    };
};

#include "CfgVehicles.hpp"
#include "CfgWeapons.hpp"
