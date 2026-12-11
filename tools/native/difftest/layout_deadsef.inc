// Layouts used by the displaced polygon generator and packet checker.
_Static_assert(sizeof(ModelTexTri) == 16, "textured triangle face");
_Static_assert(sizeof(ModelTexQuad) == 20, "textured quad face");
_Static_assert(sizeof(ModelColorTri) == 20, "coloured triangle face");
_Static_assert(sizeof(ModelColorQuad) == 24, "coloured quad face");
_Static_assert(sizeof(ModelRenderDesc) == 16, "model descriptor layout");
_Static_assert(__builtin_offsetof(ModelRenderDesc, flags) == 4, "model flags offset");
_Static_assert(sizeof(SVECTOR) == 8, "vertex and offset stride");
_Static_assert(sizeof(POLY_FT3) == 36, "native FT3 stride");
_Static_assert(sizeof(POLY_FT4) == 44, "native FT4 stride");
_Static_assert(sizeof(POLY_G3) == 32, "native G3 stride");
_Static_assert(sizeof(POLY_G4) == 40, "native G4 stride");
