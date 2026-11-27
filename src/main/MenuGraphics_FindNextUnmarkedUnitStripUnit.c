#include "types.h"
#pragma opt_loop_invariants off
typedef struct { u8 b0 : 1; } Fl;
extern struct { u8 pad[0xc0]; u32 fc0; u8 pad2[0x6d6 - 0xc4]; u8 f6d6; u8 pad3[0x76c - 0x6d7]; u8 f76c; } data_02130510;
extern u32 data_02130c04[];
extern Fl data_02130c64[];
extern u32 ClanPub_HasValueInOtherEntries(u32);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
u32 MenuGraphics_FindNextUnmarkedUnitStripUnit(void) {
    s32 i;
    s32 found;
    s32 v;
    found = 0;
    if (data_02130510.f6d6 == 1) {
        i = 0;
        goto c1;
    b1:
        v = data_02130c04[i];
        if (v == data_02130510.fc0) {
            found = 1;
            goto n1;
        }
        if (found != 0) {
            if (data_02130c64[i].b0 == 0) return data_02130c04[i];
        }
    n1:
        i++;
    c1:
        if (i < data_02130510.f76c) goto b1;
        i = 0;
        goto c2;
    b2:
        v = data_02130c04[i];
        if (data_02130c64[i].b0 == 0) return v;
        i++;
    c2:
        if (i < data_02130510.f76c) goto b2;
        v = 0;
        goto done;
    }
    if (data_02130510.f6d6 == 2) {
        i = 0;
        goto c3;
    b3:
        v = data_02130c04[i];
        if (v == data_02130510.fc0) {
            found = 1;
            goto n3;
        }
        if (found != 0) {
            if (ClanPub_HasValueInOtherEntries(v) == 0) {
                if (data_02130c64[i].b0 == 0) return v;
            }
        }
    n3:
        i++;
    c3:
        if (i < data_02130510.f76c) goto b3;
        i = 0;
        goto c4;
    b4:
        v = data_02130c04[i];
        if (ClanPub_HasValueInOtherEntries(v) == 0) {
            if (data_02130c64[i].b0 == 0) return v;
        }
        i++;
    c4:
        if (i < data_02130510.f76c) goto b4;
    }
done:
    return 0;
}
