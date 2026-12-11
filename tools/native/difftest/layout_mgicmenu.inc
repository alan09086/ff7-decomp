// Native array stride, compiled with the tested menu body.
const unsigned g_mgicmenu_layout[] = {sizeof(DRAWENV)};
_Static_assert(sizeof(MenuTable) == 18, "menu cursor layout");
_Static_assert(sizeof(MenuScrollbar) == 14, "menu scrollbar layout");
_Static_assert(sizeof(MenuRect) == 8 && sizeof(RECT) == 8, "menu rectangle payload");
_Static_assert(sizeof(ActiveCharacterData) == 1088, "active character stride");
_Static_assert(__builtin_offsetof(ActiveCharacterData, enabledMagic) == 0x108, "magic record offset");
_Static_assert(__builtin_offsetof(ActiveCharacterData, hp) == 0x10, "HP offset");
_Static_assert(__builtin_offsetof(ActiveCharacterData, mp) == 0x14, "MP offset");
_Static_assert(__builtin_offsetof(ActiveCharacterData, magAttack) == 0xC, "magic attack offset");
