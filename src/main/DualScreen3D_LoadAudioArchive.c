#include "types.h"
#pragma opt_propagation off
typedef struct { u16 h0; u16 p2; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; } G;
extern G gDualScreen3D;
typedef struct { u8 b[14]; } B14;
extern B14 gDualScreen3DAudioArchivePathBuffer;
extern const B14 gDualScreen3DAudioArchiveDirectoryStorage;
extern void strcat(void *, u32);
extern u32 SndPlayer_LoadArchive(void *, u32);
void DualScreen3D_LoadAudioArchive(u32 a, u32 b)
{
    B14 *d;
    const B14 *s;
    if (gDualScreen3D.fc != 0) return;
    d = &gDualScreen3DAudioArchivePathBuffer;
    s = &gDualScreen3DAudioArchiveDirectoryStorage;
    *d = *s;
    strcat(&gDualScreen3DAudioArchivePathBuffer, a);
    if (b != 0) {
        gDualScreen3D.fc = 0;
    } else {
        gDualScreen3D.fc = SndPlayer_LoadArchive(&gDualScreen3DAudioArchivePathBuffer, 7);
    }
}
