#include "types.h"

typedef struct { u8 p[9]; u8 a : 3; u8 g : 2; u8 h : 3; u8 pad[22]; } T;
typedef struct { u8 p[0xc]; s32 fc; } G;
extern T data_ov013_0213d1a0[];
extern s32 data_ov013_0213c20c[];
extern u8 data_ov013_0213d1e0[];
extern G data_ov013_021381e0;

extern s32 func_ov013_02135668(void);
extern s32 func_ov013_02135c50(void *a);
extern void *func_ov013_02135c30(s32 i);
extern void func_02009650(void *a, void *b, s32 n);

void func_ov013_02133c68(void)
{
    u16 i;
    if (func_ov013_02135668() == 5) {
        if (func_ov013_02135c50(data_ov013_0213d1e0) != 0) {
            i = 0;
            goto c1;
        b1:
            {
                void *r = func_ov013_02135c30(i);
                T *t = &data_ov013_0213d1a0[i];
                if (r != 0) {
                    func_02009650(r, t, 0x10);
                    data_ov013_0213c20c[i] = 1;
                } else {
                    data_ov013_0213c20c[i] = 0;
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
                T *t = &data_ov013_0213d1a0[i];
                t->g = 0;
                t->h = 0;
                data_ov013_0213c20c[i] = 0;
            }
            i++;
        c2:
            if (i < 0x10) goto b2;
            data_ov013_021381e0.fc = 0;
        } else {
            i = 0;
            goto c3;
        b3:
            data_ov013_0213c20c[i] = 0;
            i++;
        c3:
            if (i < 0x10) goto b3;
            data_ov013_021381e0.fc = 1;
        }
    } else {
        i = 0;
        goto c4;
    b4:
        data_ov013_0213c20c[i] = 0;
        i++;
    c4:
        if (i < 0x10) goto b4;
        data_ov013_021381e0.fc = 0;
    }
}
