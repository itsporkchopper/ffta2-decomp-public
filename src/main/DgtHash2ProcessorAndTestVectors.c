#include "dgt_hash2.h"

extern void DGTi_hash2_arm4_small(DgtHash2Context *, const void *, u32);
extern u8 gDgtHash2Test0ExpectedDigestStorage[];
extern u8 gDgtHash2Test1ExpectedDigestStorage[];
extern u8 gDgtHash2Test2ExpectedDigestStorage[];
extern u8 gDgtHash2Test3ExpectedDigestStorage[];
extern u8 gDgtHash2TestInput0[];
extern u8 gDgtHash2Test1InputStorage[];
extern u8 gDgtHash2RepeatedByteTestInputStorage[];
extern u8 gDgtHash2Test3InputStorage[];

DgtHash2ProcessorAndTestVectors gDgtHash2ProcessorAndTestVectors = {
    DGTi_hash2_arm4_small,
    {
        gDgtHash2Test0ExpectedDigestStorage,
        gDgtHash2Test1ExpectedDigestStorage,
        gDgtHash2Test2ExpectedDigestStorage,
        gDgtHash2Test3ExpectedDigestStorage,
    },
    {
        gDgtHash2TestInput0,
        gDgtHash2Test1InputStorage,
        gDgtHash2RepeatedByteTestInputStorage,
        gDgtHash2Test3InputStorage,
    },
    { 1, 1, 1000000, 10 },
};
