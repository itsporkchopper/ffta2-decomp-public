#include "wireless_wh_system_state.h"
#include "wireless_found_parents.h"
#include "wireless_wh_parent_param.h"

typedef struct {
    u32 scanBuffer;
    u16 channel;
    u16 maxChannelTime;
    u16 bssid[3];
} WhScanParam;

typedef struct {
    u8 p0[2];
    u16 errorCode;
    u8 p4[4];
    u16 state;
    u8 pa[0x2c];
    u16 f36;
    u16 f38;
    u8 p3a[2];
    u32 f3c;
    u8 p40[3];
    u8 f43;
} WhScanCallbackView;

typedef struct {
    u8 p0[2];
    u16 errorCode;
    u8 p4[4];
    u16 state;
    u16 aid;
} WhConnectCallbackView;

/* Scan request state, 0x0213e460..0x0213e490. MWCC lays BSS out in reverse
   definition order, so the highest object is defined first. */
u32 gWhSendBufferSize;
u32 gWhRecvBufferSize;
__declspec(align(32)) WirelessFoundParentRecord gWhBssDesc[1];
__declspec(align(32)) volatile WhScanParam gWhScanParam;
void (*gWhScanCallback)(void *);
u16 gWhRequestedScanChannel;
u16 gWhAutoConnectFlag;

extern u32 gWirelessConnectMode;
extern u8 gWhRecvBuffer[];
extern u8 gWhSendBuffer[];
extern u8 gWhDataSharingInfo[];
extern u8 gWhKeySetBuf[];
extern u16 gWhMyAid;

extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern void WirelessManager_Reset(void);
extern void WirelessManager_Finalize(void);
extern s32 WH_StateInEndChildMP(void);
extern s32 WM_StartMP(void *f, void *a, u32 b, void *c, u32 d, s32 e);
extern s32 WM_EndMP(void *f);
extern s32 WM_StartDataSharing(void *a, s32 b, s32 c, s32 d, s32 e);
extern s32 WM_StartKeySharing(void *a, s32 b);
extern s32 WM_EndKeySharing(void *a);
extern s32 WM_EndParent(void *f);
extern u32 WM_GetAllowedChannel(void);
extern u16 WM_GetDispersionScanPeriod(void);
extern s32 WM_StartScan(void *f, volatile WhScanParam *scanParameters);
extern s32 WM_EndScan(void *f);
extern s32 WM_StartConnectEx(void *f, void *d, s32 a, s32 b, s32 c);
extern void DC_InvalidateRange(void *p, s32 n);

void WH_StateOutStartParentMP(u8 *a);
s32 WH_StateInStartParentKeyShare(void);
s32 WH_StateInEndParentMP(void);
void WH_StateOutEndParentMP(u8 *a);
s32 WH_StateInEndParent(void);
void WH_StateOutEndParent(u8 *a);
s32 WH_StateInStartScan(void);
void WH_StateOutStartScan(WhScanCallbackView *a);
s32 WH_StateInEndScan(void);
void WH_StateOutEndScan(u8 *a);
s32 WH_StateInStartChild(void);
void WH_StateOutStartChild(WhConnectCallbackView *a);
s32 WH_StateInStartChildMP(void);
void WH_StateOutStartChildMP(u8 *a);
s32 WH_StartKeySharing(void);

s32 WH_StateInStartParentMP(void)
{
    s32 r;
    if (sSysState != 4 && sSysState != 6 && sSysState != 5) goto go;
    return 1;
go:
    WH_ChangeSysState(4);
    r = WM_StartMP(WH_StateOutStartParentMP, gWhRecvBuffer, (u16)gWhRecvBufferSize, gWhSendBuffer, (u16)gWhSendBufferSize, 1);
    if (r == 2) return 1;
    WH_SetError(r);
    return 0;
}

#pragma opt_propagation off
void WH_StateOutStartParentMP(u8 *a)
{
    u16 v = *(u16 *)(a + 2);
    s32 r;
    if (v != 0) {
        WH_SetError(v);
        WH_ChangeSysState(9);
        return;
    }
    switch (*(u16 *)(a + 4)) {
    case 10:
        if (gWirelessConnectMode == 2) {
            if (sSysState == 4) {
                if (WH_StateInStartParentKeyShare() != 0) return;
                WH_ChangeSysState(9);
                return;
            }
            if (sSysState != 6) goto def;
            goto fin;
        } else if (gWirelessConnectMode == 4) {
            { s32 a=3; r = WM_StartDataSharing(gWhDataSharingInfo, 0xd, a, 0xc, 1);}
            if (r != 0) {
                WH_SetError(r);
                WH_ChangeSysState(9);
                return;
            }
            WH_ChangeSysState(5);
            return;
        }
def:
        WH_ChangeSysState(4);
        break;
fin:
        break;
    case 11:
    case 12:
    case 13:
        break;
    }
}
#pragma opt_propagation reset

s32 WH_StateInStartParentKeyShare(void)
{
    s32 r;
    WH_ChangeSysState(6);
    r = WM_StartKeySharing(gWhKeySetBuf, 0xd);
    if (r == 0) return 1;
    WH_SetError(r);
    return 0;
}

s32 WH_StateInEndParentKeyShare(void)
{
    s32 r = WM_EndKeySharing(gWhKeySetBuf);
    if (r != 0) {
        WH_SetError(r);
        return 0;
    }
    if (WH_StateInEndParentMP() != 0) return 1;
    WirelessManager_Reset();
    return 0;
}

s32 WH_StateInEndParentMP(void)
{
    s32 r;
    WH_ChangeSysState(3);
    r = WM_EndMP(WH_StateOutEndParentMP);
    if (r == 2) return 1;
    WH_SetError(r);
    return 0;
}

void WH_StateOutEndParentMP(u8 *a)
{
    u16 v = *(u16 *)(a + 2);
    if (v != 0) {
        WH_SetError(v);
        WirelessManager_Reset();
        return;
    }
    if (WH_StateInEndParent() != 0) return;
    WirelessManager_Reset();
}

s32 WH_StateInEndParent(void)
{
    s32 r = WM_EndParent(WH_StateOutEndParent);
    if (r == 2) return 1;
    WH_SetError(r);
    return 0;
}

void WH_StateOutEndParent(u8 *a)
{
    u16 v = *(u16 *)(a + 2);
    if (v != 0) {
        WH_SetError(v);
        return;
    }
    WH_ChangeSysState(1);
}

s32 WH_StartScan(u32 a, u16 *b, u16 c)
{
    WH_ChangeSysState(2);
    gWhScanCallback = (void (*)(void *))a;
    gWhRequestedScanChannel = c;
    gWhScanParam.channel = 0;
    gWhAutoConnectFlag = 0;
    gWhScanParam.bssid[2] = b[2];
    gWhScanParam.bssid[1] = b[1];
    gWhScanParam.bssid[0] = b[0];
    if (WH_StateInStartScan() != 0) return 1;
    WH_ChangeSysState(9);
    return 0;
}

s32 WH_StateInStartScan(void)
{
    u32 r = WM_GetAllowedChannel();
    s32 q;
    if (r == 0x8000) {
        WH_SetError(3);
        return 0;
    }
    if (r == 0) {
        WH_SetError(0x16);
        return 0;
    }
    if (gWhRequestedScanChannel == 0) {
        while (1) {
            gWhScanParam.channel++;
            if (gWhScanParam.channel > 0x10) gWhScanParam.channel = 1;
            if (r & (1 << (gWhScanParam.channel - 1))) { goto dn; }
            else { r = r; }
        }
        dn: ;
    } else {
        gWhScanParam.channel = gWhRequestedScanChannel;
    }
    gWhScanParam.maxChannelTime = WM_GetDispersionScanPeriod();
    gWhScanParam.scanBuffer = (u32)gWhBssDesc;
    q = WM_StartScan(WH_StateOutStartScan, &gWhScanParam);
    if (q == 2) return 1;
    WH_SetError(q);
    return 0;
}

void WH_StateOutStartScan(WhScanCallbackView *a)
{
    if (a->errorCode != 0) {
        WH_SetError(a->errorCode);
        WH_ChangeSysState(9);
        return;
    }
    if (sSysState != 2) {
        if (WH_StateInEndScan() != 0) return;
        WH_ChangeSysState(9);
        return;
    }
    switch (a->state) {
    case 3:
        return;
    case 4:
        break;
    case 5: {
        s32 ok;
        DC_InvalidateRange(gWhBssDesc, 0xc0);
        ok = 0; if (a->f36 >= 0x10) { ok = (a->f38 == 1); }
        if (ok) {
            if (a->f3c == gWhParentParam.gameGroupId) {
                switch (a->f43 & 3) { case 1: {
                    if (gWhScanCallback != 0) gWhScanCallback(gWhBssDesc);
                    if (gWhAutoConnectFlag != 0) {
                        if (WH_StateInEndScan() != 0) return;
                        WH_ChangeSysState(9);
                        return;
                    }
                }}
            }
        }
        break;
    }
    }
    if (WH_StateInStartScan() != 0) return;
    WH_ChangeSysState(9);
}

s32 WH_EndScan(void)
{
    if (sSysState != 2) return 0;
    WH_ChangeSysState(3);
    return 1;
}

s32 WH_StateInEndScan(void)
{
    s32 r = WM_EndScan(WH_StateOutEndScan);
    if (r == 2) return 1;
    WH_SetError(r);
    return 0;
}

void WH_StateOutEndScan(u8 *a)
{
    u16 v = *(u16 *)(a + 2);
    if (v != 0) {
        WH_SetError(v);
        return;
    }
    WH_ChangeSysState(1);
    if (gWhAutoConnectFlag == 0) return;
    if (WH_StateInStartChild() != 0) return;
    WH_ChangeSysState(9);
}

s32 WH_StateInStartChild(void)
{
    s32 r;
    if (sSysState != 4 && sSysState != 6 && sSysState != 5) goto go;
    return 1;
go:
    WH_ChangeSysState(3);
    r = WM_StartConnectEx(WH_StateOutStartChild, gWhBssDesc, 0, 1, 0);
    if (r == 2) return 1;
    WH_SetError(r);
    return 0;
}

void WH_StateOutStartChild(WhConnectCallbackView *a)
{
    if (a->errorCode != 0) {
        WH_SetError(a->errorCode);
        if (a->errorCode == 0xc) {
            WH_ChangeSysState(9);
        } else if (a->errorCode == 0xb) {
            WH_ChangeSysState(9);
        } else if (a->errorCode == 1) {
            WH_ChangeSysState(8);
        } else {
            WH_ChangeSysState(9);
        }
        return;
    }
    if (a->state == 8) return;
    if (a->state == 7) {
        WH_ChangeSysState(4);
        if (WH_StateInStartChildMP() == 0) {
            WH_ChangeSysState(3);
            return;
        }
        gWhMyAid = a->aid;
        return;
    }
    if (a->state == 6) return;
    if (a->state == 9) {
        WH_SetError(0x14);
        WH_ChangeSysState(9);
        return;
    }
    if (a->state == 0x1a) return;
    WH_ChangeSysState(9);
}

s32 WH_StateInStartChildMP(void)
{
    s32 r = WM_StartMP(WH_StateOutStartChildMP, gWhRecvBuffer, (u16)gWhRecvBufferSize, gWhSendBuffer, (u16)gWhSendBufferSize, 1);
    if (r == 2) return 1;
    WH_SetError(r);
    return 0;
}

#pragma opt_propagation off
void WH_StateOutStartChildMP(u8 *a)
{
    u16 v = *(u16 *)(a + 2);
    s32 r;
    if (v != 0) {
        if (v == 0xf || v == 0x9 || v == 0xd) return;
        WH_SetError(v);
        WirelessManager_Reset();
        return;
    }
    switch (*(u16 *)(a + 4)) {
    case 10:
        if (gWirelessConnectMode == 3) {
            if (sSysState == 6) return;
            if (sSysState == 4) {
                if (WH_StartKeySharing() != 0) return;
                WirelessManager_Finalize();
                return;
            }
            goto def;
        } else if (gWirelessConnectMode == 5) {
            { s32 a3=3; r = WM_StartDataSharing(gWhDataSharingInfo, 0xd, a3, 0xc, 1);}
            if (r != 0) {
                WH_SetError(r);
                WirelessManager_Finalize();
                return;
            }
            WH_ChangeSysState(5);
            return;
        }
def:
        WH_ChangeSysState(4);
        break;
    case 11:
    case 12:
    case 13:
        break;
    }
}
#pragma opt_propagation reset

s32 WH_StartKeySharing(void)
{
    s32 r;
    if (sSysState == 6) return 1;
    if (sSysState != 4) return 0;
    WH_ChangeSysState(6);
    r = WM_StartKeySharing(gWhKeySetBuf, 0xd);
    if (r == 0) return 1;
    WH_SetError(r);
    return 0;
}

#pragma opt_propagation off
s32 WH_EndKeySharing(void)
{
    s32 r;
    if (sSysState != 6) return 0;
    WH_ChangeSysState(3);
    r = WM_EndKeySharing(gWhKeySetBuf);
    if (r != 0) {
        WH_SetError(r);
        return 0;
    }
    r = WH_StateInEndChildMP() == 0 ? 0 : (r = 0, 1);
    return r;
}
#pragma opt_propagation reset
