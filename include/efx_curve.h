#ifndef FFTA2_EFX_CURVE_H
#define FFTA2_EFX_CURVE_H

#include "types.h"
#include "assert_size.h"

/*
 * Effect curve descriptors, shared by the node resource (EfxNodeResource,
 * efx_node.h) and the element resource (EfxElementResource,
 * efx_element_resource.h). They live in their own header because
 * efx_node.h includes efx_element.h, so the element resource cannot take
 * them from efx_node.h.
 */

/* ------------------------------------------------------------------------ */
/* Curve descriptors (docs/formats/efx.md "Curve descriptor (16 bytes)")      */
/* ------------------------------------------------------------------------ */

/* One point of a curve table: Curve_EvaluateTrack returns the value of the
 * first point whose key equals x and interpolates between neighbours
 * (src/ov000/Curve_EvaluateTrack.c:19-31). */
typedef struct EfxCurveKey {
    s32 key;                         /* +0 compared with x (src/ov000/Curve_EvaluateTrack.c:20,23-25) */
    s32 value;                       /* +4 src/ov000/Curve_EvaluateTrack.c:21,23,26; one-point tables read it directly (src/ov000/Curve_EvaluateChannel.c:13,21) */
} EfxCurveKey;
SYSTEM_DATA_ASSERT_SIZE(EfxCurveKey, 8);

#define EFX_CURVE_TABLE_BASE 0       /* table index of the base values (src/ov000/Curve_EvaluateTrack.c:12) */
#define EFX_CURVE_TABLE_VARIATION 1  /* table index of the random variation limits (src/ov000/Curve_EvaluateChannel.c:17-25) */

/* A scalar curve. Evaluated as fx12 by Curve_EvaluateChannel ("chan") or as
 * an integer by Curve_EvaluateLinearIntegerChannel ("lin"); same layout. */
typedef struct EfxCurve {
    EfxCurveKey *tables[2];          /* 0x0 base, variation: pool offsets until relocated, then pointers (src/ov000/Curve_RelocateChannelTables.c:6-7); src/ov000/Curve_EvaluateTrack.c:12 */
    u16 loopLengths[2];              /* 0x8 per table: non-zero and x above it, x = x mod it (src/ov000/Curve_EvaluateTrack.c:13-16) */
    u8 keyCounts[2];                 /* 0xc per table: 0 none, 1 constant, more interpolated (src/ov000/Curve_EvaluateChannel.c:10-24; src/ov000/Curve_EvaluateTrack.c:32) */
    u16 unk_e_0 : 4;                 /* 0xe bits 0-3 */
    u16 variationMode : 4;           /* 0xe bits 4-7: how the variation limit varies the base (src/ov000/Curve_ApplyRandomVariation.c:9) */
    u16 unk_e_8 : 8;                 /* 0xe bits 8-15 */
} EfxCurve;
SYSTEM_DATA_ASSERT_SIZE(EfxCurve, 0x10);

/* Three curves evaluated as one vector by Curve_EvaluateVector. */
typedef struct EfxCurveVector {
    EfxCurve components[3];          /* 0x00 x, y, z: relocated one by one (src/ov000/Curve_RelocateVectorTables.c:7-9); src/ov000/Curve_EvaluateVector.c:98-100 */
    u8 shareBase : 1;                /* 0x30 bit 0: components share table 0 by baseGrouping (src/ov000/Curve_EvaluateVector.c:24-31) */
    u8 shareVariation : 1;           /* 0x30 bit 1: components share one random sample by variationGrouping (src/ov000/Curve_EvaluateVector.c:24-25) */
    u8 valueMode : 2;                /* 0x30 bits 2-3: 0 = (0, 0, 0), 1 = (0x1000, 0x1000, 0x1000), else evaluated (src/ov000/Curve_EvaluateVector.c:16-23) */
    u8 unk_30_4 : 4;                 /* 0x30 bits 4-7 */
    u8 baseGrouping;                 /* 0x31 which components share table 0 (src/ov000/Curve_EvaluateVector.c:25,32) */
    u8 variationGrouping;            /* 0x32 which components share the random sample (src/ov000/Curve_EvaluateVector.c:25) */
    u8 unk_33;                       /* 0x33 */
} EfxCurveVector;
SYSTEM_DATA_ASSERT_SIZE(EfxCurveVector, 0x34); /* src/ov000/Curve_RelocateVectorTables.c:10 */

/* Four integer curves evaluated as one packed colour by
 * Curve_EvaluateColorChannels. */
typedef struct EfxCurveColor {
    EfxCurve channels[4];            /* 0x00 red, green, blue, alpha: src/ov000/Curve_RelocateColorTables.c:6-9; src/ov000/Curve_EvaluateColorChannels.c:61-64 */
    u8 shareBase : 1;                /* 0x40 bit 0 (src/ov000/Curve_EvaluateColorChannels.c:34-35) */
    u8 shareVariation : 1;           /* 0x40 bit 1 (src/ov000/Curve_EvaluateColorChannels.c:34-35) */
    u8 unk_40_2 : 6;                 /* 0x40 bits 2-7 */
    u8 unk_41[3];                    /* 0x41 */
} EfxCurveColor;
SYSTEM_DATA_ASSERT_SIZE(EfxCurveColor, 0x44); /* src/ov000/Curve_RelocateColorTables.c:10 */

#endif
