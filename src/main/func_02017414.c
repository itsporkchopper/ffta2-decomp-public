#include "types.h"

typedef struct {
    s8 sign;
    s8 unused;
    s16 exp;
    struct {
        u8 length;
        u8 text[32];
    } sig;
} decimal;

extern void func_02017378(decimal *, const char *, s16);
extern void func_020171f4(decimal *, const decimal *, const decimal *);
extern const char data_0211bd30[];
extern const char data_0211bd60[];
extern const char data_0211bd88[];
extern const char data_0211bda0[];
extern const char data_0211bdb0[];
extern const char data_0211bdb8[];
extern const char data_0211bdc0[];
extern const char data_0211bdc8[];
extern const char data_0211bdd0[];
extern const char data_0211bdd4[];
extern const char data_0211bdd8[];
extern const char data_0211bddc[];
extern const char data_0211bde0[];
extern const char data_0211bde4[];
extern const char data_0211bde8[];
extern const char data_0211bdec[];
extern const char data_0211bdf0[];
extern const char data_0211bdf4[];
extern const char data_0211bdf8[];
extern const char data_0211bdfc[];
extern const char data_0211be00[];

void func_02017414(decimal *result, s32 n)
{
    decimal d1;
    decimal d2;

    switch (n) {
    case -64:
        func_02017378(result, data_0211bd30, -20);
        return;
    case -53:
        func_02017378(result, data_0211bd60, -16);
        return;
    case -32:
        func_02017378(result, data_0211bd88, -10);
        return;
    case -16:
        func_02017378(result, data_0211bda0, -5);
        return;
    case -8:
        func_02017378(result, data_0211bdb0, -3);
        return;
    case -7:
        func_02017378(result, data_0211bdb8, -3);
        return;
    case -6:
        func_02017378(result, data_0211bdc0, -2);
        return;
    case -5:
        func_02017378(result, data_0211bdc8, -2);
        return;
    case -4:
        func_02017378(result, data_0211bdd0, -2);
        return;
    case -3:
        func_02017378(result, data_0211bdd4, -1);
        return;
    case -2:
        func_02017378(result, data_0211bdd8, -1);
        return;
    case -1:
        func_02017378(result, data_0211bddc, -1);
        return;
    case 0:
        func_02017378(result, data_0211bde0, 0);
        return;
    case 1:
        func_02017378(result, data_0211bde4, 0);
        return;
    case 2:
        func_02017378(result, data_0211bde8, 0);
        return;
    case 3:
        func_02017378(result, data_0211bdec, 0);
        return;
    case 4:
        func_02017378(result, data_0211bdf0, 1);
        return;
    case 5:
        func_02017378(result, data_0211bdf4, 1);
        return;
    case 6:
        func_02017378(result, data_0211bdf8, 1);
        return;
    case 7:
        func_02017378(result, data_0211bdfc, 2);
        return;
    case 8:
        func_02017378(result, data_0211be00, 2);
        return;
    default:
        func_02017414(&d1, (s32)(n + ((n & 0x80000000) >> 31)) >> 1);
        func_020171f4(result, &d1, &d1);
        if (n & 1) {
            d2 = *result;
            if (n > 0) {
                func_02017378(&d1, data_0211bde4, 0);
            } else {
                func_02017378(&d1, data_0211bddc, -1);
            }
            func_020171f4(result, &d2, &d1);
        }
        return;
    }
}
