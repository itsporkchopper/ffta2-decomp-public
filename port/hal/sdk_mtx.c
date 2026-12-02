/* The SDK's MTX matrix setters (identity, scale, rotation, copies between
 * shapes), translated store for store from the ROM's hand-written assembly
 * in src/main/<name>.s. Matrices are fx32 (1.0 = 0x1000) words in
 * row-major order at a DS address: 22 = 2x2, 33 = 3x3, 43 = 4 rows of 3,
 * 44 = 4x4. Rotations take sin and cos (fx32). Each returns the word the
 * asm leaves in r0: the matrix (or source) pointer after its last
 * write-back stmia/ldmia. */
#include "hal.h"

#define ONE 0x1000u

static inline void put(khdays_ref m, u32 i, u32 v) { wr32(m + 4 * i, v); }

/* src/main/MTX_Copy33To44_.s: rows of 3 plus 0, then 0 0 0 1 */
u32 MTX_Copy33To44_(khdays_ref src, khdays_ref dst)
{
    for (u32 row = 0; row < 3; row++) {
        u32 a = rd32(src), b = rd32(src + 4), c = rd32(src + 8);
        src += 12;
        put(dst, 0, a);
        put(dst, 1, b);
        put(dst, 2, c);
        put(dst, 3, 0);
        dst += 16;
    }
    put(dst, 0, 0);
    put(dst, 1, 0);
    put(dst, 2, 0);
    put(dst, 3, ONE);
    return src;
}

/* src/main/MTX_Copy44To43_.s: the first 3 words of each row */
u32 MTX_Copy44To43_(khdays_ref src, khdays_ref dst)
{
    for (u32 row = 0; row < 4; row++) {
        u32 a = rd32(src), b = rd32(src + 4), c = rd32(src + 8);
        src += 16;
        put(dst, 0, a);
        put(dst, 1, b);
        put(dst, 2, c);
        dst += 12;
    }
    return src;
}

/* src/main/MTX_Identity22_.s */
u32 MTX_Identity22_(khdays_ref m)
{
    put(m, 0, ONE);
    put(m, 1, 0);
    put(m, 2, 0);
    put(m, 3, ONE);
    return m + 0x10;
}

/* src/main/MTX_Identity33_.s: m[8] first, then m[0..7] */
u32 MTX_Identity33_(khdays_ref m)
{
    put(m, 8, ONE);
    for (u32 i = 0; i < 8; i++)
        put(m, i, (i == 0 || i == 4) ? ONE : 0);
    return m + 0x20;
}

/* src/main/MTX_Identity43_.s: m[0..11] in order */
u32 MTX_Identity43_(khdays_ref m)
{
    for (u32 i = 0; i < 12; i++)
        put(m, i, (i == 0 || i == 4 || i == 8) ? ONE : 0);
    return m + 0x30;
}

/* src/main/MTX_Identity44_.s: m[0..15] in order */
u32 MTX_Identity44_(khdays_ref m)
{
    for (u32 i = 0; i < 16; i++)
        put(m, i, (i % 5 == 0) ? ONE : 0);
    return m + 0x40;
}

/* src/main/MTX_RotX44_.s (Thumb): rows 1 0 0 0 / 0 c s 0 / 0 -s c 0 /
 * 0 0 0 1; the sin/cos words first, then the rest in order */
u32 MTX_RotX44_(khdays_ref m, u32 s, u32 c)
{
    put(m, 5, c);
    put(m, 10, c);
    put(m, 6, s);
    put(m, 9, -s);
    put(m, 0, ONE);
    put(m, 1, 0);
    put(m, 2, 0);
    put(m, 3, 0);
    put(m, 4, 0);
    put(m, 7, 0);
    put(m, 8, 0);
    put(m, 11, 0);
    put(m, 12, 0);
    put(m, 13, 0);
    put(m, 14, 0);
    put(m, 15, ONE);
    return m + 0x3c;
}

/* src/main/MTX_RotY44_.s (Thumb): c 0 -s 0 / 0 1 0 0 / s 0 c 0 / 0 0 0 1 */
u32 MTX_RotY44_(khdays_ref m, u32 s, u32 c)
{
    put(m, 0, c);
    put(m, 10, c);
    put(m, 8, s);
    put(m, 2, -s);
    put(m, 1, 0);
    put(m, 3, 0);
    put(m, 4, 0);
    put(m, 5, ONE);
    put(m, 6, 0);
    put(m, 7, 0);
    put(m, 9, 0);
    put(m, 11, 0);
    put(m, 12, 0);
    put(m, 13, 0);
    put(m, 14, 0);
    put(m, 15, ONE);
    return m + 0x40;
}

/* src/main/MTX_RotZ33_.s (Thumb): c s 0 / -s c 0 / 0 0 1 */
u32 MTX_RotZ33_(khdays_ref m, u32 s, u32 c)
{
    put(m, 0, c);
    put(m, 1, s);
    put(m, 2, 0);
    put(m, 3, -s);
    put(m, 4, c);
    put(m, 5, 0);
    put(m, 6, 0);
    put(m, 7, 0);
    put(m, 8, ONE);
    return m + 0x14;
}

/* src/main/MTX_RotZ43_.s (Thumb): c s 0 / -s c 0 / 0 0 1 / 0 0 0 */
u32 MTX_RotZ43_(khdays_ref m, u32 s, u32 c)
{
    put(m, 0, c);
    put(m, 1, s);
    put(m, 2, 0);
    put(m, 3, -s);
    put(m, 4, c);
    put(m, 5, 0);
    put(m, 6, 0);
    put(m, 7, 0);
    put(m, 8, ONE);
    put(m, 9, 0);
    put(m, 10, 0);
    put(m, 11, 0);
    return m + 0x30;
}

/* src/main/MTX_RotZ44_.s (Thumb): c s 0 0 / -s c 0 0 / 0 0 1 0 / 0 0 0 1 */
u32 MTX_RotZ44_(khdays_ref m, u32 s, u32 c)
{
    put(m, 0, c);
    put(m, 5, c);
    put(m, 1, s);
    put(m, 4, -s);
    put(m, 2, 0);
    put(m, 3, 0);
    put(m, 6, 0);
    put(m, 7, 0);
    put(m, 8, 0);
    put(m, 9, 0);
    put(m, 10, ONE);
    put(m, 11, 0);
    put(m, 12, 0);
    put(m, 13, 0);
    put(m, 14, 0);
    put(m, 15, ONE);
    return m + 0x40;
}

/* src/main/MTX_Scale22_.s (Thumb): x 0 / 0 y */
u32 MTX_Scale22_(khdays_ref m, u32 x, u32 y)
{
    put(m, 0, x);
    put(m, 3, y);
    put(m, 1, 0);
    put(m, 2, 0);
    return m + 0x0c;
}

/* src/main/MTX_Scale33_.s (Thumb): diag(x, y, z) */
u32 MTX_Scale33_(khdays_ref m, u32 x, u32 y, u32 z)
{
    put(m, 0, x);
    put(m, 8, z);
    put(m, 1, 0);
    put(m, 2, 0);
    put(m, 3, 0);
    put(m, 4, y);
    put(m, 5, 0);
    put(m, 6, 0);
    put(m, 7, 0);
    return m + 0x20;
}

/* src/main/MTX_Scale43_.s (Thumb): diag(x, y, z) and a zero 4th row */
u32 MTX_Scale43_(khdays_ref m, u32 x, u32 y, u32 z)
{
    MTX_Scale33_(m, x, y, z);
    put(m, 9, 0);
    put(m, 10, 0);
    put(m, 11, 0);
    return m + 0x30;
}

/* src/main/MTX_Scale44_.s (Thumb): diag(x, y, z, 1) */
u32 MTX_Scale44_(khdays_ref m, u32 x, u32 y, u32 z)
{
    put(m, 0, x);
    put(m, 5, y);
    put(m, 1, 0);
    put(m, 2, 0);
    put(m, 3, 0);
    put(m, 4, 0);
    put(m, 6, 0);
    put(m, 7, 0);
    put(m, 8, 0);
    put(m, 9, 0);
    put(m, 10, z);
    put(m, 11, 0);
    put(m, 12, 0);
    put(m, 13, 0);
    put(m, 14, 0);
    put(m, 15, ONE);
    return m + 0x3c;
}
