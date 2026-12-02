#include "current_transform_matrix_storage.h"

// linker-alias: gCurrentTransformMatrix gCurrentTransformPostMatrix 0x40 .bss
// linker-alias: gCurrentTransformYRow gCurrentTransformPostMatrix 0x50 .bss
// linker-alias: gCurrentTransformZRow gCurrentTransformPostMatrix 0x60 .bss
// linker-alias: gCurrentTransformTranslationRow gCurrentTransformPostMatrix 0x70 .bss
CurrentTransformMatrixStorage gCurrentTransformPostMatrix;
