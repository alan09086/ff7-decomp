
// Native offsets must follow the headers used to compile the tested body.
const unsigned g_condor_layout[] = {
    sizeof(CondorDrawBuffer), __builtin_offsetof(CondorDrawBuffer, unk5330),
    __builtin_offsetof(CondorDrawBuffer, tileModes), sizeof(SPRT_16), sizeof(DR_MODE)
};
const unsigned g_condor_frame_layout[] = {
    sizeof(CondorDrawBuffer), __builtin_offsetof(CondorDrawBuffer, unk0070),
    __builtin_offsetof(CondorDrawBuffer, sprites), __builtin_offsetof(CondorDrawBuffer, offsets),
    sizeof(CondorDrawOffset), __builtin_offsetof(CondorDrawOffset, position),
    __builtin_offsetof(CondorDrawBuffer, marks), sizeof(POLY_FT4),
    sizeof(CondorSpriteRun), __builtin_offsetof(CondorSpriteRun, drawMode)
};
