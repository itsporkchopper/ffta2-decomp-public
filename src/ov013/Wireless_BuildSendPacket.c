#include "types.h"
#pragma opt_propagation off

typedef struct { u8 p0[4]; u16 f4; u16 f6; u8 f8; u8 a : 3; u8 g : 2; u8 h : 3; s8 name[22]; } T;
typedef struct { u8 p0[8]; u16 f8; u8 pa[2]; s32 fc; u8 p10[8]; s32 f18; s32 f1c; } G;
typedef struct { s32 f0; u8 p4[4]; u16 f8; u8 pa[2]; u8 fc; } H;
typedef struct { u8 p[8]; s32 f8; } Q;
extern G gWirelessSession;
extern H gWirelessHandshakeSendUpdatePending;
extern Q *gWirelessUi;
extern s8 gWirelessSendPacketName[];

extern T *Wireless_GetSendPacket(void);
extern s32 WH_GetLinkLevel(void);

#pragma opt_strength_reduction off
void Wireless_BuildSendPacket(void)
{
    T *t;
    s32 i;
    if (gWirelessSession.fc != 0) return;
    gWirelessSession.f8++;
    t = Wireless_GetSendPacket();
    { u8 fl; fl = gWirelessSession.f1c == 1 ? 0 : (fl = 0, 1); t->a = fl; }
    t->g = WH_GetLinkLevel();
    t->h = 0;
    t->f6 = gWirelessSession.f8;
    gWirelessUi->f8 = WH_GetLinkLevel();
    switch (gWirelessSession.f1c) {
    case 5:
    case 6:
        if (gWirelessHandshakeSendUpdatePending.f0 != 0) {
            t->f4 = gWirelessHandshakeSendUpdatePending.f8;
            i = 0;
            for (;;) {
                t->name[i] = gWirelessSendPacketName[i];
                if (((volatile s8 *)gWirelessSendPacketName)[i] == 0) break;
                i++;
            }
            t->f8 = gWirelessHandshakeSendUpdatePending.fc;
            gWirelessHandshakeSendUpdatePending.f0 = 0;
        }
        break;
    }
    if (gWirelessSession.f18 != 0) {
        t->h = gWirelessSession.f18 * t->g + t->h;
        if (gWirelessSession.f18 > 0) gWirelessSession.f18 = 1 - gWirelessSession.f18;
        else gWirelessSession.f18 = -1 - gWirelessSession.f18;
    }
}
