#include "types.h"

typedef struct {
    u16 id;
    s8 s2;
    s8 s3;
} Ent;

typedef struct {
    u8 pad0[0x13];
    u8 b13;
    u8 b14;
    u8 b15;
    u8 b16;
    u8 b17;
    u8 b18;
} Info;

extern s32 Inventory_CountOwnedEquipmentEntries(void);
extern s32 Unit_GetProperty(void *, s32);
extern s32 Unit_HasItemClassPermissionOverride(void *);
extern s32 Unit_GetDataProperty(void *, s32);
extern Ent *Inventory_GetOwnedEquipmentEntryByOrdinal(s32);
extern s32 ItemMenu_GetItemCategory(u16);
extern s32 Unit_CountEquippedItemCopies(void *, u16);
extern s32 Unit_CheckEquipmentForTemplateAndType(s32, s32, s32, s32, u16 *, s32, s8);
extern Info *ItemData_GetRecord(u16);
extern s32 SaveData_GetByteVariable(s32);

u16 PartyMenu_SelectRankedEquipmentCandidate(void *obj, u16 *arr, s32 lo, s32 hi, s32 n) {
    Ent *e;
    s32 ba, bb;
    s32 a, b;
    s32 i;
    s32 v40;
    s32 t;
    s32 bc;
    s32 c;
    s32 v30;
    s32 cnt;
    s32 flag;
    u16 ret;
    s32 v20;
    s32 v4;
    s32 v6;
    s32 x, j;
    Info *p;

    cnt = Inventory_CountOwnedEquipmentEntries();
    ret = 0;
    v4 = (u8)Unit_GetProperty(obj, 4);
    v6 = (u8)Unit_GetProperty(obj, 6);
    v40 = Unit_HasItemClassPermissionOverride(obj);
    v20 = (u16)Unit_GetProperty(obj, 0x29);
    v30 = Unit_GetDataProperty(obj, 0x7c);
    bb = ba = -1;
    bc = -1;
    i = 0;
    goto cond;
body:
    {
        flag = 0;
        e = Inventory_GetOwnedEquipmentEntryByOrdinal(i);
        t = ItemMenu_GetItemCategory(e->id);
        if (t < lo || hi < t) goto next;
        x = e->s2 - Unit_CountEquippedItemCopies(obj, e->id);
        j = 0;
        goto icond;
ibody:
        if (e->id == arr[j]) x++;
        j++;
icond:
        if (j <= n - 1) goto ibody;
        if (x >= e->s3) goto next;
        arr[n] = e->id;
        if (Unit_CheckEquipmentForTemplateAndType(v4, v6, v40, v20, arr, 0, n) != 0) goto next;
        p = ItemData_GetRecord(e->id);
        a = ba;
        b = bb;
        c = bc;
        switch (t) {
        case 0:
        case 1:
        case 2:
            a = p->b13;
            b = p->b15;
            if (e->id == 0x3f) a += SaveData_GetByteVariable(5);
            if (v30 > a) goto next;
            if (a == ba) {
                if (b <= bb) goto next;
                flag = 1;
            }
            break;
        case 5:
            a = p->b18;
            b = p->b14;
            c = p->b16;
            if (a == ba) {
                if (b < bb) goto next;
                flag = 1;
                if (b == bb) {
                    if (c > bc) goto fin;
                    goto next;
                }
            }
            break;
        case 3:
        case 4:
            a = p->b14;
            b = p->b16;
            if (e->id == 0x152) a += SaveData_GetByteVariable(6);
            if (a == ba) {
                if (b <= bb) goto next;
                flag = 1;
            }
            break;
        default:
            break;
        }
fin:
        if (a > ba || flag) {
            bc = c;
            ret = e->id;
            ba = a;
            bb = b;
            arr[n] = ret;
        }
    }
next:
    i++;
cond:
    if (i < cnt) goto body;
    return ret;
}
