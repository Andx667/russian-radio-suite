#define COMPONENT r187p1
#define COMPONENT_BEAUTIFIED R-187P1
#include "\z\rusr\addons\main\script_mod.hpp"
#include "\z\rusr\addons\main\script_macros.hpp"
#include "\z\rusr\addons\common\script_radio.hpp"

// The radio item and ACRE2 component. ACRE2 only looks at inventory items whose classname
// starts with "ACRE" (sys_core getGear, sys_server masterIdTracker), so the radio can't use
// the rusr_ prefix.
#define RADIO_CLASS ACRE_RUSR_R187P1
