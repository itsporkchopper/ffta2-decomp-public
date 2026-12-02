#include "types.h"

typedef struct { u8 path[0x100]; } EfxArchivePathBuffer;

const EfxArchivePathBuffer gEfxAudioArchivePathTemplateStorage = { "sound/effect/" };
