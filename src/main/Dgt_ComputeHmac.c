#include "dgt_hash2.h"

void Dgt_ComputeHmac(u8 *out, u8 *msg, s32 mlen, u8 *key, s32 klen, DgtHash2HmacDescriptor *h)
{
    u8 kh[0x40];
    u8 ipad[0x40];
    u8 opad[0x40];
    s32 i;

    u8 *q;
    u8 *p;

    if (out == 0 || msg == 0 || mlen == 0 || key == 0 || klen == 0 || h == 0) {
        return;
    }
    if (klen > h->blockLength) {
        h->reset(h->context);
        h->update(h->context, key, klen);
        h->finalize(h->context, kh);
        klen = h->digestLength;
        key = kh;
    }
    i = 0;
    if (klen > 0) {
        p = ipad;
        do {
            *p++ = key[i] ^ 0x36;
            i++;
        } while (i < klen);
    }
    if (i < h->blockLength) {
        p = ipad + i;
        do {
            *p++ = 0x36;
            i++;
        } while (i < h->blockLength);
    }
    h->reset(h->context);
    h->update(h->context, ipad, h->blockLength);
    h->update(h->context, msg, mlen);
    h->finalize(h->context, h->digest);
    i = 0;
    if (klen > 0) {
        p = opad;
        do {
            *p++ = key[i] ^ 0x5c;
            i++;
        } while (i < klen);
    }
    if (i < h->blockLength) {
        q = opad + i;
        do {
            *q++ = 0x5c;
            i++;
        } while (i < h->blockLength);
    }

    h->reset(h->context);
    h->update(h->context, opad, h->blockLength);
    h->update(h->context, h->digest, h->digestLength);
    h->finalize(h->context, out);
}
