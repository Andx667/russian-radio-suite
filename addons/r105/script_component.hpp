#define COMPONENT r105
#define COMPONENT_BEAUTIFIED R-105D
#include "\z\rusr\addons\main\script_mod.hpp"
#include "\z\rusr\addons\main\script_macros.hpp"
#include "\z\rusr\addons\common\script_radio.hpp"

// The radio item and ACRE2 component, and the rack of its station. ACRE2 only looks at inventory
// items whose classname starts with "ACRE" (sys_core getGear, sys_server masterIdTracker), so
// they can't use the rusr_ prefix.
#define RADIO_CLASS ACRE_RUSR_R105D
#define RACK_CLASS ACRE_RUSR_R105D_RACK
