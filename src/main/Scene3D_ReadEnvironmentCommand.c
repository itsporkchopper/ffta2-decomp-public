#include "scene3d_environment_command.h"

extern void MI_CpuCopy8(void *, void *, u32);
u32 Scene3D_ReadEnvironmentCommand(Scene3DCommandReader *commandReader, Scene3DEnvironmentCommandCarrier *destination)
{
    u8 *buf = (u8 *)commandReader->commandDataAddress;
    u32 pos = commandReader->readOffset;
    u32 n;
    if (pos == ((u32 *)buf)[1]) {
        return 1;
    }
    switch (buf[pos]) {
    case 0: n = 0xc; break;
    case 1: n = 4; break;
    case 2: n = 4; break;
    case 3: n = 4; break;
    case 4: n = 4; break;
    case 5: n = 8; break;
    case 6: n = 4; break;
    case 7: n = 0xc; break;
    case 8: n = 4; break;
    case 9: n = 4; break;
    case 10: n = 8; break;
    case 11: n = 8; break;
    case 12: n = 8; break;
    case 13: n = 0x10; break;
    case 14: n = 4; break;
    case 15: n = 0xc; break;
    case 16: n = 8; break;
    case 17: n = 4; break;
    }
    MI_CpuCopy8(buf + pos, destination, n);
    commandReader->readOffset += n;
    return 0;
}
