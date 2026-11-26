#include "types.h"

void Shop_SortRecipeIngredientIds(u16 *o, u16 *i)
{
    u32 c = i[2];
    u32 a, b;
    if (c == 0) {
        o[2] = 0;
        b = i[1];
        a = i[0];
        if (a < b) {
            o[0] = a;
            c = i[1];
        } else {
            o[0] = b;
            c = i[0];
        }
        o[1] = c;
        return;
    }
    b = i[1];
    a = i[0];
    if (a < b && b < c) {
        o[0] = a; o[1] = i[1]; o[2] = i[2];
        return;
    }
    if (a < c && c < b) {
        o[0] = a; o[1] = i[2]; o[2] = i[1];
        return;
    }
    if (b < a && a < c) {
        o[0] = b; o[1] = i[0]; o[2] = i[2];
        return;
    }
    if (b < c && c < a) {
        o[0] = b; o[1] = i[2]; o[2] = i[0];
        return;
    }
    if (c < a && a < b) {
        o[0] = c; o[1] = i[0]; o[2] = i[1];
        return;
    }
    if (c < b && b < a) {
        o[0] = c; o[1] = i[1]; o[2] = i[0];
    }
}
