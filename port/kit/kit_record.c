/* Animated PNG output: see kit_record.h. The layout is the APNG one: IHDR,
 * acTL (frame count, patched when the file is finished), then for each
 * frame an fcTL and its pixels (IDAT for the first, fdAT after), IEND. */
#include "kit_record.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>

struct KitRecorder {
    FILE *f;
    int w, h, scale, ticks;
    int frames, failed;
    unsigned int sequence;
    long count_at; /* file offset of the acTL chunk */
    unsigned char *raw, *packed;
    size_t raw_size;
    uLongf packed_max;
};

static void put32(unsigned char *p, unsigned int v)
{
    p[0] = (unsigned char)(v >> 24), p[1] = (unsigned char)(v >> 16), p[2] = (unsigned char)(v >> 8), p[3] = (unsigned char)v;
}

static int chunk(FILE *f, const char *type, const unsigned char *head_data, unsigned int head_size,
                 const unsigned char *data, unsigned int size)
{
    unsigned char head[8], tail[4];
    put32(head, head_size + size);
    memcpy(head + 4, type, 4);
    unsigned long crc = crc32(0, head + 4, 4);
    if (head_size)
        crc = crc32(crc, head_data, head_size);
    if (size)
        crc = crc32(crc, data, size);
    put32(tail, (unsigned int)crc);
    return fwrite(head, 1, 8, f) == 8 && (!head_size || fwrite(head_data, 1, head_size, f) == head_size) &&
           (!size || fwrite(data, 1, size, f) == size) && fwrite(tail, 1, 4, f) == 4;
}

static int write_count(KitRecorder *r)
{
    unsigned char body[8];
    put32(body, (unsigned int)(r->frames > 0 ? r->frames : 1));
    put32(body + 4, 0); /* loop forever */
    return chunk(r->f, "acTL", body, 8, NULL, 0);
}

KitRecorder *kit_record_begin(const char *path, int w, int h, int scale, int ticks)
{
    if (!path || w <= 0 || h <= 0 || w > UI_W || h > UI_H || scale < 1 || scale > 6 || ticks < 1 || ticks > 60000)
        return NULL;
    KitRecorder *r = calloc(1, sizeof *r);
    if (!r)
        return NULL;
    r->w = w, r->h = h, r->scale = scale, r->ticks = ticks;
    size_t ow = (size_t)w * scale, oh = (size_t)h * scale;
    r->raw_size = oh * (1 + ow * 4);
    r->packed_max = compressBound((uLong)r->raw_size);
    r->raw = malloc(r->raw_size);
    r->packed = malloc(r->packed_max);
    r->f = r->raw && r->packed ? fopen(path, "wb") : NULL;
    if (!r->f) {
        free(r->raw);
        free(r->packed);
        free(r);
        return NULL;
    }
    static const unsigned char signature[8] = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1a, '\n'};
    unsigned char header[13] = {0};
    put32(header, (unsigned int)ow);
    put32(header + 4, (unsigned int)oh);
    header[8] = 8;
    header[9] = 6;
    r->failed = !(fwrite(signature, 1, 8, r->f) == 8 && chunk(r->f, "IHDR", header, 13, NULL, 0));
    r->count_at = ftell(r->f);
    r->failed = r->failed || r->count_at < 0 || !write_count(r);
    return r;
}

int kit_record_frame(KitRecorder *r, const Canvas *c, int x, int y)
{
    if (!r || !c || r->failed)
        return -1;
    unsigned char *p = r->raw;
    for (int j = 0; j < r->h; j++) {
        unsigned char *row = p;
        *p++ = 0;
        for (int i = 0; i < r->w; i++) {
            int sx = x + i, sy = y + j;
            unsigned int v = sx >= 0 && sy >= 0 && sx < UI_W && sy < UI_H ? c->px[sy][sx] : 0, a = v >> 24;
            unsigned char out[4];
            for (int k = 0; k < 3; k++) {
                unsigned int ch = (v >> (8 * k)) & 0xff;
                ch = a ? (ch * 255 + a / 2) / a : 0; /* the canvas is premultiplied */
                out[k] = (unsigned char)(ch > 255 ? 255 : ch);
            }
            out[3] = (unsigned char)a;
            for (int s = 0; s < r->scale; s++, p += 4)
                memcpy(p, out, 4);
        }
        size_t row_size = (size_t)(p - row);
        for (int s = 1; s < r->scale; s++, p += row_size)
            memcpy(p, row, row_size);
    }
    uLongf packed = r->packed_max;
    if (compress2(r->packed, &packed, r->raw, (uLong)r->raw_size, 6) != Z_OK) {
        r->failed = 1;
        return -1;
    }
    unsigned char control[26] = {0}, seq[4];
    put32(control, r->sequence++);
    put32(control + 4, (unsigned int)(r->w * r->scale));
    put32(control + 8, (unsigned int)(r->h * r->scale));
    control[20] = (unsigned char)(r->ticks >> 8), control[21] = (unsigned char)r->ticks; /* delay numerator */
    control[22] = 0, control[23] = 60;                                                  /* over 60 */
    /* dispose 0 (keep), blend 0 (replace): each frame is the whole picture */
    int ok = chunk(r->f, "fcTL", control, 26, NULL, 0);
    if (r->frames == 0)
        ok = ok && chunk(r->f, "IDAT", NULL, 0, r->packed, (unsigned int)packed);
    else {
        put32(seq, r->sequence++);
        ok = ok && chunk(r->f, "fdAT", seq, 4, r->packed, (unsigned int)packed);
    }
    if (!ok) {
        r->failed = 1;
        return -1;
    }
    r->frames++;
    return 0;
}

int kit_record_count(const KitRecorder *r)
{
    return r ? r->frames : 0;
}

int kit_record_end(KitRecorder *r)
{
    if (!r)
        return -1;
    int ok = !r->failed && r->frames > 0 && chunk(r->f, "IEND", NULL, 0, NULL, 0);
    ok = ok && fseek(r->f, r->count_at, SEEK_SET) == 0 && write_count(r);
    ok = fclose(r->f) == 0 && ok;
    free(r->raw);
    free(r->packed);
    free(r);
    return ok ? 0 : -1;
}
