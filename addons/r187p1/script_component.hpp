#define COMPONENT r187p1
#define COMPONENT_BEAUTIFIED R-187P1
#include "\z\rusr\addons\main\script_mod.hpp"
#include "\z\rusr\addons\main\script_macros.hpp"

// The radio item. ACRE2 only looks at inventory items whose classname starts with "ACRE", so
// the item already has the name the ACRE2 radio will need; until then it is a plain item that
// ACRE2 ignores (it acts only on items with acre_hasUnique/acre_isUnique).
#define RADIO_CLASS ACRE_RUSR_R187P1
