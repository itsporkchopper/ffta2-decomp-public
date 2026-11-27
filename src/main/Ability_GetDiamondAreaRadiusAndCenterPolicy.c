#include "types.h"
typedef struct { u8 p0[0xd]; u8 d; } S;
extern S *AbilityData_GetRecord(void);
BOOL Ability_GetDiamondAreaRadiusAndCenterPolicy(s32 unused, s32 *out) {
    BOOL r = 1;
    S *s = AbilityData_GetRecord();
    s32 c;
    *out = 0;
    c = s->d;
    if (c > 5) goto hi;
    if (c < 1) goto end;
    switch (c) { case 1: goto L1; }
    switch (c) { case 4: goto L4; }
    if (c == 5) *out = 1;
    goto end;
hi:
    if (c > 13) goto end;
    if (c < 12) goto end;
    switch (c) { case 12: goto L12; }
    if (c == 13) *out = 2;
    goto end;
L1:
    *out = 0;
    goto end;
L4:
    *out = 1;
    r = 0;
    goto end;
L12:
    *out = 2;
    r = 0;
end:
    return r;
}
