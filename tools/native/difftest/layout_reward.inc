// Fixed layouts used by the reward-menu generator and rectangle normalizer.
_Static_assert(sizeof(Unk80069830) == 6, "reward notification stride");
_Static_assert(sizeof(MenuRect) == 8 && sizeof(RECT) == 8, "menu rectangle payload");
_Static_assert(sizeof(CharacterLevelData) == 12, "level record stride");
_Static_assert(__builtin_offsetof(CharacterLevelData, level) == 9, "level offset");
_Static_assert(__builtin_offsetof(CharacterLevelData, newLimitBreaks) == 10, "limit flags offset");
_Static_assert(sizeof(ActiveCharacterData) == 1088, "active character stride");
_Static_assert(__builtin_offsetof(ActiveCharacterData, hp) == 0x10, "HP offset");
_Static_assert(__builtin_offsetof(ActiveCharacterData, baseHp) == 0x12, "base HP offset");
_Static_assert(__builtin_offsetof(SaveWork, partyID) == 0x4F8, "party IDs offset");
_Static_assert(sizeof(Savemap.party[0]) == 132, "saved character stride");
_Static_assert(sizeof(BattleItemReward) == 6, "item reward stride");
