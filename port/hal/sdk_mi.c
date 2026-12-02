/* The SDK's MI memory routines (copy, fill, clear, swap, the BIOS CpuSet
 * call and the LZ8/RL8/Huffman/backward decompressors), translated store
 * for store from the ROM's hand-written assembly in src/main/<name>.s.
 * Every pointer is a DS address (khdays_ref). The copy, fill and clear
 * routines are given I/O registers as sources and destinations (e.g.
 * MIi_CpuClear32(0, 0x04000330, 0x10), MI_Copy64B(0x04000640, ...)), so
 * they access memory through khdays_vload/vstore at the asm's widths; the
 * decompressors write plain memory. Each returns the word the asm leaves in
 * r0, since a void caller's caller may read it (tools/native/abi_repairs.tsv
 * `tail SaveData_ClearRecordedUnitAssociationStorage MI_CpuFill8`). */
#include "hal.h"
#include "hal_arm.h"

#define LD16(r) khdays_vload16(r)
#define LD32(r) khdays_vload32(r)
#define ST16(r, v) khdays_vstore16((r), (v))
#define ST32(r, v) khdays_vstore32((r), (v))

/* src/main/MI_CpuCopy8.s: any alignment; odd edges merged into halfwords */
u32 MI_CpuCopy8(khdays_ref src, khdays_ref dst, u32 n)
{
    u32 r3, r12;
    khdays_ref end;
    if (n == 0)
        return src;
    if (dst & 1) {
        r12 = LD16(dst - 1) & 0xff;
        if (src & 1)
            r3 = LD16(src - 1) >> 8;
        else
            r3 = LD16(src);
        ST16(dst - 1, r12 | r3 << 8);
        src++;
        dst++;
        if (--n == 0)
            return src;
    }
    if ((dst ^ src) & 1) {
        /* dst even, src odd: halfwords re-paired a byte apart */
        src &= ~1u;
        r12 = LD16(src);
        src += 2;
        r3 = r12 >> 8;
        while (n >= 2) {
            r12 = LD16(src);
            src += 2;
            r12 = r3 | r12 << 8;
            ST16(dst, r12);
            dst += 2;
            r3 = r12 >> 16;
            n -= 2;
        }
        if (!(n & 1))
            return src;
        r12 = (LD16(dst) & 0xff00) | r3;
        ST16(dst, r12);
        return src;
    }
    if ((dst ^ src) & 2) {
        /* both even, not word co-aligned: halfwords */
        r3 = n & ~1u;
        if (r3) {
            n -= r3;
            end = r3 + dst;
            do {
                r3 = LD16(src);
                src += 2;
                ST16(dst, r3);
                dst += 2;
            } while (dst < end);
        }
    } else if (n >= 2) {
        if (dst & 2) {
            r3 = LD16(src);
            src += 2;
            ST16(dst, r3);
            dst += 2;
            n -= 2;
            if (n == 0)
                return src;
        }
        r3 = n & ~3u;
        if (r3) {
            n -= r3;
            end = r3 + dst;
            do {
                r3 = LD32(src);
                src += 4;
                ST32(dst, r3);
                dst += 4;
            } while (dst < end);
        }
        if (n & 2) {
            r3 = LD16(src);
            src += 2;
            ST16(dst, r3);
            dst += 2;
        }
    }
    if (!(n & 1))
        return src;
    {
        u32 d = LD16(dst);
        u32 s = LD16(src);
        u32 v = (d & 0xff00) | (s & 0xff);
        ST16(dst, v);
        return v;
    }
}

/* src/main/MI_CpuFill8.s: the value's low byte (the asm doubles the whole
 * word, so bits above 8 leak into the pattern as on the DS) */
u32 MI_CpuFill8(khdays_ref dst, u32 v, u32 n)
{
    u32 r3;
    khdays_ref end;
    if (n == 0)
        return dst;
    if (dst & 1) {
        r3 = (LD16(dst - 1) & 0xff) | v << 8;
        ST16(dst - 1, r3);
        dst++;
        if (--n == 0)
            return dst;
    }
    if (n >= 2) {
        v |= v << 8;
        if (dst & 2) {
            ST16(dst, v);
            dst += 2;
            n -= 2;
            if (n == 0)
                return dst;
        }
        v |= v << 16;
        r3 = n & ~3u;
        if (r3) {
            n -= r3;
            end = r3 + dst;
            do {
                ST32(dst, v);
                dst += 4;
            } while (dst < end);
        }
        if (n & 2) {
            ST16(dst, v);
            dst += 2;
        }
    }
    if (!(n & 1))
        return dst;
    r3 = LD16(dst) & 0xff00;
    ST16(dst, (v & 0xff) | r3);
    return dst;
}

/* src/main/MIi_CpuClear16.s: halfwords at dst + i while i < n (signed) */
u32 MIi_CpuClear16(u32 v, khdays_ref dst, u32 n)
{
    for (u32 i = 0; (s32)i < (s32)n; i += 2)
        ST16(dst + i, v);
    return v;
}

/* src/main/MIi_CpuClear32.s: words while dst < dst + n (signed) */
u32 MIi_CpuClear32(u32 v, khdays_ref dst, u32 n)
{
    khdays_ref end = dst + n;
    for (; (s32)dst < (s32)end; dst += 4)
        ST32(dst, v);
    return v;
}

/* src/main/MIi_CpuClearFast.s: 32-byte blocks (stmia of eight), then words */
u32 MIi_CpuClearFast(u32 v, khdays_ref dst, u32 n)
{
    khdays_ref end = dst + n;
    khdays_ref blocks = dst + ((n >> 5) << 5);
    for (; (s32)dst < (s32)blocks; dst += 32)
        for (u32 i = 0; i < 32; i += 4)
            ST32(dst + i, v);
    for (; (s32)dst < (s32)end; dst += 4)
        ST32(dst, v);
    return v;
}

/* src/main/MIi_CpuCopy16.s: halfwords at offset i while i < n (signed) */
u32 MIi_CpuCopy16(khdays_ref src, khdays_ref dst, u32 n)
{
    for (u32 i = 0; (s32)i < (s32)n; i += 2) {
        u32 h = LD16(src + i);
        ST16(dst + i, h);
    }
    return src;
}

/* src/main/MIi_CpuCopy32.s: words while dst < dst + n (signed) */
u32 MIi_CpuCopy32(khdays_ref src, khdays_ref dst, u32 n)
{
    khdays_ref end = dst + n;
    for (; (s32)dst < (s32)end; dst += 4, src += 4) {
        u32 w = LD32(src);
        ST32(dst, w);
    }
    return src;
}

/* src/main/MIi_CpuCopyFast.s: 32-byte blocks (eight loads, then eight
 * stores), then words */
u32 MIi_CpuCopyFast(khdays_ref src, khdays_ref dst, u32 n)
{
    khdays_ref end = dst + n;
    khdays_ref blocks = dst + ((n >> 5) << 5);
    for (; (s32)dst < (s32)blocks; dst += 32, src += 32) {
        u32 w[8];
        for (u32 i = 0; i < 8; i++)
            w[i] = LD32(src + 4 * i);
        for (u32 i = 0; i < 8; i++)
            ST32(dst + 4 * i, w[i]);
    }
    for (; (s32)dst < (s32)end; dst += 4, src += 4) {
        u32 w = LD32(src);
        ST32(dst, w);
    }
    return src;
}

/* one ldmia/stmia pair of k words; *first gets the first word loaded */
static void copy_group(khdays_ref *src, khdays_ref *dst, u32 k, u32 *first)
{
    u32 w[4];
    for (u32 i = 0; i < k; i++)
        w[i] = LD32(*src + 4 * i);
    for (u32 i = 0; i < k; i++)
        ST32(*dst + 4 * i, w[i]);
    *src += 4 * k;
    *dst += 4 * k;
    if (first)
        *first = w[0];
}

/* src/main/MI_Copy32B.s: 3 + 3 + 2 words */
u32 MI_Copy32B(khdays_ref src, khdays_ref dst)
{
    copy_group(&src, &dst, 3, 0);
    copy_group(&src, &dst, 3, 0);
    copy_group(&src, &dst, 2, 0);
    return src;
}

/* src/main/MI_Copy36B.s: 3 x 3 words */
u32 MI_Copy36B(khdays_ref src, khdays_ref dst)
{
    for (int i = 0; i < 3; i++)
        copy_group(&src, &dst, 3, 0);
    return src;
}

/* src/main/MI_Copy48B.s: 4 x 3 words */
u32 MI_Copy48B(khdays_ref src, khdays_ref dst)
{
    for (int i = 0; i < 4; i++)
        copy_group(&src, &dst, 3, 0);
    return src;
}

/* src/main/MI_Copy64B.s: 4 x 3 words, then 4 (ldmia r0, {r0, ...}: r0 is
 * left holding the 13th word) */
u32 MI_Copy64B(khdays_ref src, khdays_ref dst)
{
    u32 r0;
    for (int i = 0; i < 4; i++)
        copy_group(&src, &dst, 3, 0);
    copy_group(&src, &dst, 4, &r0);
    return r0;
}

/* src/main/MI_SwapWord.s: swp r0, r0, [r1] */
u32 MI_SwapWord(u32 v, khdays_ref p)
{
    u32 old = LD32(p);
    ST32(p, v);
    return old;
}

/* src/main/CpuSet.s is `swi 0xb`: the BIOS's CpuSet, as GBATEK and
 * khdays-port's port/hal/sdk_bios.c give it. control bits 0-20: units;
 * bit 24: fill (the source unit read once); bit 26: 32-bit units, else 16.
 * Addresses are aligned down to the unit. Its caller (CTRDGi_InitCommon,
 * control 0x05000001) ignores the registers the BIOS returns. */
void CpuSet(khdays_ref src, khdays_ref dst, u32 control)
{
    u32 count = control & 0x1fffff;
    int fill = (control >> 24) & 1;
    if ((control >> 26) & 1) {
        src &= ~3u;
        dst &= ~3u;
        u32 v = fill ? LD32(src) : 0;
        for (u32 i = 0; i < count; i++)
            ST32(dst + 4 * i, fill ? v : LD32(src + 4 * i));
    } else {
        src &= ~1u;
        dst &= ~1u;
        u32 v = fill ? LD16(src) : 0;
        for (u32 i = 0; i < count; i++)
            ST16(dst + 2 * i, fill ? v : LD16(src + 2 * i));
    }
}

/* src/main/MI_UncompressLZ8.s: header word (size << 8), then flag bytes,
 * MSB first: 0 a literal byte, 1 a pair (len-3) << 12 | (disp-1). No clamp
 * to the size: a pair may run past it, as on the DS. Returns the source
 * pointer after the last byte read. */
u32 MI_UncompressLZ8(khdays_ref src, khdays_ref dst)
{
    s32 n = (s32)(rd32(src) >> 8);
    src += 4;
    while (n > 0) {
        u32 flags = rd8(src++);
        for (s32 bit = 8; --bit >= 0;) {
            if (!(flags & 0x80)) {
                wr8(dst++, rd8(src++));
                n--;
            } else {
                s32 len = 3 + (s32)(rd8(src) >> 4);
                u32 disp = ((rd8(src) & 0xf) << 8 | rd8(src + 1)) + 1;
                src += 2;
                n -= len;
                do {
                    wr8(dst, rd8(dst - disp));
                    dst++;
                } while (--len > 0);
            }
            if (n <= 0)
                break;
            flags <<= 1;
        }
    }
    return src;
}

/* src/main/MI_UncompressRL8.s: flag byte bit 7 clear: (f & 0x7f) + 1
 * literal bytes; set: (f & 0x7f) + 3 copies of the next byte */
u32 MI_UncompressRL8(khdays_ref src, khdays_ref dst)
{
    s32 n = (s32)(rd32(src) >> 8);
    src += 4;
    while (n > 0) {
        u32 f = rd8(src++);
        s32 len = (s32)(f & 0x7f);
        if (!(f & 0x80)) {
            len += 1;
            n -= len;
            do
                wr8(dst++, rd8(src++));
            while (--len > 0);
        } else {
            len += 3;
            n -= len;
            u32 b = rd8(src++);
            do
                wr8(dst++, b);
            while (--len > 0);
        }
    }
    return src;
}

/* src/main/MI_UncompressHuffman.s: header byte low nibble = bits per symbol
 * (4 or 8), tree at src + 4 (size byte, then nodes: offset in bits 0-5,
 * bit 7/6 = left/right child is data), then 32-bit words read MSB first.
 * Symbols pack into a word from the top down ((bits & 7) + 4 per word);
 * only whole words are written, and the size counts down by 4 per word. */
u32 MI_UncompressHuffman(khdays_ref src, khdays_ref dst)
{
    khdays_ref tree = src + 4;
    khdays_ref root = tree + 1;
    u32 bits = rd8(src) & 0xf;
    u32 acc = 0, count = 0;
    u32 per_word = (bits & 7) + 4;
    s32 n = (s32)(rd32(src) >> 8);
    src = tree + ((rd8(tree) + 1) << 1);
    khdays_ref node = root;
    while (n > 0) {
        s32 left = 32;
        u32 word = rd32(src);
        src += 4;
        for (;;) {
            if (--left < 0)
                break;
            u32 bit = word >> 31;
            u32 flagged = (u32)rd8(node) << bit;
            khdays_ref child = ((node >> 1) << 1) + (((rd8(node) & 0x3f) + 1) << 1);
            node = child + bit;
            if (flagged & 0x80) {
                acc = arm_lsr(acc, bits);
                acc |= arm_lsl(rd8(node), 32 - bits);
                node = root;
                if (++count == per_word) {
                    wr32(dst, acc);
                    dst += 4;
                    n -= 4;
                    count = 0;
                }
            }
            if (n <= 0)
                break;
            word <<= 1;
        }
    }
    return src;
}

/* src/main/MIi_UncompressBackward.s (crt0's in-place LZ, read backward
 * from the end): end[-8] = header length << 24 | compressed length, end[-4]
 * = growth. Pairs: 12-bit displacement + 2 from the current output, length
 * (hi >> 4) + 3. The trailing cache clean/invalidate loop has no native
 * effect; r0 is 0 on every return. */
u32 MIi_UncompressBackward(khdays_ref end)
{
    if (end == 0)
        return 0;
    u32 w0 = rd32(end - 8);
    u32 w1 = rd32(end - 4);
    khdays_ref out = end + w1;
    khdays_ref in = end - (w0 >> 24);
    khdays_ref limit = end - (w0 & 0x00ffffff);
    while ((s32)in > (s32)limit) {
        u32 flags = rd8(--in);
        for (s32 bit = 8; --bit >= 0;) {
            if (!(flags & 0x80)) {
                u32 b = rd8(--in);
                wr8(--out, b);
            } else {
                u32 hi = rd8(--in);
                u32 lo = rd8(--in);
                u32 disp = ((lo | hi << 8) & ~0xf000u) + 2;
                s32 len = (s32)hi + 0x20;
                do {
                    u32 b = rd8(out + disp);
                    wr8(--out, b);
                    len -= 0x10;
                } while (len >= 0);
            }
            flags <<= 1;
            if (!((s32)in > (s32)limit))
                return 0;
        }
    }
    return 0;
}
