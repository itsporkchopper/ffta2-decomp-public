#include "types.h"

typedef struct { u8 p[9]; u8 a : 3; u8 g : 2; u8 h : 3; u8 pad[22]; } T;
typedef struct { u8 p[0xc]; s32 fc; } G;
extern T gWirelessSharedData[];
extern s32 gWirelessSharedDataValid[];
extern u8 gWirelessSendPacket[];
extern G gWirelessSession;

extern s32 WH_GetSystemState(void);
extern s32 WirelessManager_StepDataSharing(void *a);
extern void *WH_GetSharedDataAdr(s32 i);
extern void MI_CpuCopy8(void *a, void *b, s32 n);

void Wireless_StepDataSharing(void)
{
    u16 i;
    if (WH_GetSystemState() == 5) {
        if (WirelessManager_StepDataSharing(gWirelessSendPacket) != 0) {
            i = 0;
            goto c1;
        b1:
            {
                void *r = WH_GetSharedDataAdr(i);
                T *t = &gWirelessSharedData[i];
                if (r != 0) {
                    MI_CpuCopy8(r, t, 0x10);
                    gWirelessSharedDataValid[i] = 1;
                } else {
                    gWirelessSharedDataValid[i] = 0;
                    t->g = 0;
                    t->h = 0;
                }
            }
            i++;
        c1:
            if (i < 2) goto b1;
            goto c2;
        b2:
            {
                T *t = &gWirelessSharedData[i];
                t->g = 0;
                t->h = 0;
                gWirelessSharedDataValid[i] = 0;
            }
            i++;
        c2:
            if (i < 0x10) goto b2;
            gWirelessSession.fc = 0;
        } else {
            i = 0;
            goto c3;
        b3:
            gWirelessSharedDataValid[i] = 0;
            i++;
        c3:
            if (i < 0x10) goto b3;
            gWirelessSession.fc = 1;
        }
    } else {
        i = 0;
        goto c4;
    b4:
        gWirelessSharedDataValid[i] = 0;
        i++;
    c4:
        if (i < 0x10) goto b4;
        gWirelessSession.fc = 0;
    }
}
