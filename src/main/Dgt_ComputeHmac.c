#include "types.h"

typedef struct H {
    s32 dlen;
    s32 bs;
    void *ctx;
    u8 *digest;
    void (*init)(void *);
    void (*upd)(void *, u8 *, s32);
    void (*fin)(void *, u8 *);
} H;

void Dgt_ComputeHmac(u8 *out, u8 *msg, s32 mlen, u8 *key, s32 klen, H *h)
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
    if (klen > h->bs) {
        h->init(h->ctx);
        h->upd(h->ctx, key, klen);
        h->fin(h->ctx, kh);
        klen = h->dlen;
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
    if (i < h->bs) {
        p = ipad + i;
        do {
            *p++ = 0x36;
            i++;
        } while (i < h->bs);
    }
    h->init(h->ctx);
    h->upd(h->ctx, ipad, h->bs);
    h->upd(h->ctx, msg, mlen);
    h->fin(h->ctx, h->digest);
    i = 0;
    if (klen > 0) {
        p = opad;
        do {
            *p++ = key[i] ^ 0x5c;
            i++;
        } while (i < klen);
    }
    if (i < h->bs) {
        q = opad + i;
        do {
            *q++ = 0x5c;
            i++;
        } while (i < h->bs);
    }

    h->init(h->ctx);
    h->upd(h->ctx, opad, h->bs);
    h->upd(h->ctx, h->digest, h->dlen);
    h->fin(h->ctx, out);
}
