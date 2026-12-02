#include "types.h"

typedef struct { u32 fileId : 24; u32 flags : 8; } W;
typedef struct { u32 fileId; u16 waveArcNo[4]; } R;

extern R *NNS_SndArcGetBankInfo(u32 idx);
extern W *NNS_SndArcGetWaveArcInfo(u32 idx);
extern u32 NNS_SndArcGetFileAddress(u32 idx);
extern u32 NnsSndArc_LoadBankFile(u32 fileId, u32 heap, u32 setAddress);
extern u32 NNSi_SndArcLoadWaveArc(u32 waveArcNo, u32 flags, u32 heap, u32 setAddress, u32 *out);
extern u32 NnsSndArc_LoadInstrumentWaves(u32 a, u32 bankData, u32 c, u32 d, u32 e);
extern void SND_AssignWaveArc(u32 bank, u32 i, u32 n);

u32 NNSi_SndArcLoadBank(u32 bankNo, u32 loadFlag, u32 heap, u32 setAddress, u32 *bankOut)
{
    R *bankInfo = NNS_SndArcGetBankInfo(bankNo);
    u32 bankData;
    s32 waveSlot;
    u32 loadWaveFlag;
    W *waveArcInfo;
    u32 waveArcData;
    u32 rc;
    if (bankInfo == 0) {
        return 4;
    }
    if (loadFlag & 2) {
        bankData = NnsSndArc_LoadBankFile(bankInfo->fileId, heap, setAddress);
        if (bankData == 0) {
            return 8;
        }
    } else {
        bankData = NNS_SndArcGetFileAddress(bankInfo->fileId);
    }
    loadWaveFlag = loadFlag & 4;
    for (waveSlot = 0; waveSlot < 4; waveSlot++) {
        if (bankInfo->waveArcNo[waveSlot] == 0xffff) {
            continue;
        }
        waveArcInfo = NNS_SndArcGetWaveArcInfo(bankInfo->waveArcNo[waveSlot]);
        if (waveArcInfo == 0) {
            return 5;
        }
        rc = NNSi_SndArcLoadWaveArc(bankInfo->waveArcNo[waveSlot], loadFlag, heap, setAddress, &waveArcData);
        if (rc != 0) {
            return rc;
        }
        if ((waveArcInfo->flags & 1) && loadWaveFlag != 0) {
            if (NnsSndArc_LoadInstrumentWaves(waveArcData, bankData, waveSlot, waveArcInfo->fileId, heap) == 0) {
                return 9;
            }
        }
        if (bankData != 0 && waveArcData != 0) {
            SND_AssignWaveArc(bankData, waveSlot, waveArcData);
        }
    }
    if (bankOut != 0) {
        *bankOut = bankData;
    }
    return 0;
}
