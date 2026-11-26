#include "types.h"

typedef struct {
    u8 pad0[0x85];
    u8 f85;
    u8 pad86[0xd1 - 0x86];
    u8 fd1;
    s16 fd2;
    u16 fd4;
    u8 padd6[0xec - 0xd6];
    void *fec;
    u8 pad0f0[0xf8 - 0xf0];
    void *ff8;
} O;

extern u8 data_ov007_02142788[];
extern u8 data_ov007_0214278c[];
extern u8 data_ov007_02142790[];
extern u8 data_ov007_02142794[];
extern u8 data_ov007_02142798[];
extern u32 func_020e5540(void);
extern void func_020e5560(void *);
extern void func_0210691c(u32);
extern void MenuWidget_HideContentElements(void *);
extern void func_ov007_0213bce0(void *, u32);

void MenuWidget_ProcessCompositeChoiceResult(O *o)
{
    u32 flag = 0;
    u32 v;
    if (o->ff8 == 0) {
        return;
    }
    if (func_020e5540() == 0) {
        return;
    }
    func_020e5560(o->ff8);
    o->ff8 = 0;
    func_0210691c(1);
    if (o->fd2 == -1) {
        o->f85 = 0;
        return;
    }
    v = 0;
    switch (o->fd1) {
    case 0:
    case 1:
        v = 2;
        break;
    case 2:
        flag = 1;
        v = data_ov007_02142788[o->fd2];
        break;
    case 3:
        v = data_ov007_0214278c[o->fd2];
        break;
    case 4:
        flag = 1;
        v = data_ov007_02142790[o->fd2];
        break;
    case 5:
        v = data_ov007_02142794[o->fd2];
        break;
    case 7:
        flag = 1;
        v = data_ov007_02142798[o->fd2];
        break;
    case 15:
        break;
    case 13:
        v = 5;
        break;
    }
    if (flag != 0) {
        if (v == 5) {
            o->fd1 = 13;
            o->fd4 = 10;
            MenuWidget_HideContentElements(o->fec);
            return;
        }
        flag = 0;
    }
    if (flag == 0 && v != 0) {
        func_ov007_0213bce0(o->fec, 0);
    }
    o->f85 = v;
}
