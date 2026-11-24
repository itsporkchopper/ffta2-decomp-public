#include "types.h"
#pragma opt_propagation off

typedef struct {
    u16 mode;
    u8 pad2[0x1fe];
    u32 f200, f204, f208, f20c;
} H;

typedef struct {
    u32 f0, f4, f8, fc, f10, f14;
} G;

extern G data_0212095c;
extern u8 data_02120974[];
extern u8 data_0211b9a0[];
extern u32 OS_GetLockID(void);
extern void func_020103dc(void);
extern void FS_InitArchive(void *);
extern void FS_RegisterArchiveName(void *, void *, u32);
extern void FS_SetArchiveProc(void *, void *, u32);
extern BOOL FS_LoadArchive(void *, u32, u32, u32, u32, u32, void *, void *);
extern void func_0200c654(void);
extern void func_0200c65c(void);
extern void func_0200c60c(void);
extern void func_0200c6c8(void);
extern void func_0200c6d0(void);

void func_0200c6d8(u32 a)
{
    H *p;

    data_0212095c.f4 = a;
    data_0212095c.f0 = OS_GetLockID();
    data_0212095c.f8 = 0;
    data_0212095c.fc = 0;
    data_0212095c.f10 = 0;
    data_0212095c.f14 = 0;
    func_020103dc();
    FS_InitArchive(data_02120974);
    FS_RegisterArchiveName(data_02120974, data_0211b9a0, 3);
    p = (H *)0x027ffc40;
    if (p->mode == 2) {
        data_0212095c.f8 = -1;
        data_0212095c.fc = 0;
        data_0212095c.f10 = -1;
        data_0212095c.f14 = 0;
        FS_SetArchiveProc(data_02120974, func_0200c6d0, -1);
        FS_LoadArchive(data_02120974, 0, 0, 0, 0, 0, func_0200c6c8, func_0200c654);
    } else {
        u32 v1, v2;
        FS_SetArchiveProc(data_02120974, func_0200c65c, 0x602);
        v1 = p->f200;
        if (v1 != -1 && v1 != 0 && (v2 = p->f208) != -1 && v2 != 0) {
            FS_LoadArchive(data_02120974, 0, v2, p->f20c, v1, p->f204,
                          func_0200c60c, func_0200c654);
        }
    }
}
