#pragma opt_propagation off
#include "types.h"
typedef struct {
    u8 ok : 1;
    u8 type : 7;
    u8 b1;
    u16 code;
    u16 w4;
} R;
extern const u8 data_ov007_0214279c[];
extern u32 MenuWidget_HasTextContentMatchingFilter(u32 a);
extern u32 MenuWidget_HasEntryMatchingFilter(u32 a);
extern u32 MenuWidget_CollectFilteredEntryIdsThunk(u32 a, void *b, u32 c);
extern u32 MenuWidget_CollectFilteredMessageImageIdsThunk(u32 a, void *b, u32 c);
extern u32 MenuWidget_IsTypeFourMessageImage(u32 a);
extern u32 MenuWidget_IsMessageImageFlagSet(u32 a);

u32 MenuWidget_BuildPackedChoiceAvailabilityRecord(u8 t, R *r)
{
    u8 buf[0x84];
    u32 n;
    u8 *p;
    u32 j;
    u8 *q;
    u32 i;

    r->ok = 0;
    r->type = t;
    r->b1 = data_ov007_0214279c[t];
    r->w4 = 0xffff;
    switch (t) {
    case 0:
        if (MenuWidget_HasTextContentMatchingFilter(3) == 0) {
            r->code = 0xafdb;
        } else {
            r->code = 0xafda;
            r->ok = 1;
        }
        break;
    case 1:
        if (MenuWidget_HasEntryMatchingFilter(0x20030) == 0) {
            r->code = 0xafdd;
        } else {
            r->code = 0xafdc;
            r->ok = 1;
        }
        break;
    case 2:
        if (MenuWidget_HasEntryMatchingFilter(0x2100) == 0) {
            r->code = 0xafe1;
        } else {
            r->code = 0xafe0;
            r->ok = 1;
        }
        break;
    case 3:
        if (MenuWidget_CollectFilteredEntryIdsThunk(0x4002100, buf, 1) != 0) {
            r->code = 0xafdf;
            r->ok = 1;
            r->w4 = *(u16 *)buf;
        } else if (MenuWidget_HasEntryMatchingFilter(0x40) != 0) {
            r->code = 0xafde;
            r->ok = 1;
        } else {
            return 0;
        }
        break;
    case 4:
        n = MenuWidget_CollectFilteredMessageImageIdsThunk(3, buf + 2, 0x80);
        if (n == 0) {
            r->code = 0xafe4;
            break;
        }
        j = 0;
        p = buf + 2;
        goto c1;
    b1:
        if (MenuWidget_IsTypeFourMessageImage(p[j]) != 0) {
            r->code = 0xafe2;
            r->ok = 1;
            goto e1;
        }
        j++;
    c1:
        if (j < n) goto b1;
    e1:
        if (r->ok == 0) {
            i = 0;
            goto c2;
        b2:
            q = buf + 2;
            if (MenuWidget_IsMessageImageFlagSet(q[i]) == 0) {
                r->code = 0xaff5;
                r->ok = 1;
                goto e2;
            }
            i++;
        c2:
            if (i < n) goto b2;
        e2:
            if (r->ok == 0) {
                r->code = 0xafe3;
                r->ok = 1;
            }
        }
        break;
    }
    return 1;
}
