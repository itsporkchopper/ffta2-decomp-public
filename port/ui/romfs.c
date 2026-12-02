/* The game's files from the ROM image; see romfs.h. Mirrors tools/ffta2fs.py
 * (NitroRom._walk, hash_path, PcArchive._bucket/resolve/entry_bytes,
 * PakIndex.entry, Pak.read, uncompress_lz8, uncompress_rl8). Every field is
 * read bytewise (the formats are unaligned) and every range is checked in
 * 64 bits against its container before it is touched. */
#include "romfs.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    const unsigned char *p;
    uint64_t n;
} Span;

static struct {
    Span rom, fnt, fat, idx, bin;
    uint32_t buckets;           /* pc.idx word 0 (FileEntry.c:157) */
} fs;

static uint32_t le16(const unsigned char *p) { return p[0] | p[1] << 8; }
static uint32_t le32(const unsigned char *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }

/* Whether [OFF, OFF + LEN) lies inside S. */
static int inside(Span s, uint64_t off, uint64_t len) { return off <= s.n && len <= s.n - off; }

static unsigned char *dup_bytes(const unsigned char *p, uint64_t n, unsigned int *size)
{
    unsigned char *out = malloc(n ? (size_t)n : 1);
    if (!out)
        return NULL;
    if (n)
        memcpy(out, p, (size_t)n);
    if (size)
        *size = (unsigned int)n;
    return out;
}

/* ------------------------------------------------------------ NitroFS */

/* File id of PATH below directory DIR (NitroRom._walk), or -1. */
static int64_t fnt_find(uint32_t dir, const char *path, int depth)
{
    if (depth > 32 || !inside(fs.fnt, (uint64_t)(dir & 0xfff) * 8, 8))
        return -1;
    const unsigned char *d = fs.fnt.p + (dir & 0xfff) * 8;
    uint64_t p = le32(d);
    uint32_t fid = le16(d + 4);
    const char *slash = strchr(path, '/');
    size_t want = slash ? (size_t)(slash - path) : strlen(path);
    for (;;) {
        if (!inside(fs.fnt, p, 1))
            return -1;
        unsigned int n = fs.fnt.p[p++];
        if (n == 0)
            return -1;
        unsigned int len = n & 0x7f;
        if (!inside(fs.fnt, p, len))
            return -1;
        int match = len == want && !memcmp(fs.fnt.p + p, path, len);
        p += len;
        if (n & 0x80) {
            if (!inside(fs.fnt, p, 2))
                return -1;
            uint32_t child = le16(fs.fnt.p + p);
            p += 2;
            if (match && slash)
                return fnt_find(child, slash + 1, depth + 1);
        } else {
            if (match && !slash)
                return fid;
            fid++;
        }
    }
}

const unsigned char *romfs_file(const char *path, unsigned int *size)
{
    if (!fs.rom.p || !path)
        return NULL;
    int64_t fid = fnt_find(0xf000, path, 0);
    if (fid < 0 || !inside(fs.fat, (uint64_t)fid * 8, 8))
        return NULL;
    const unsigned char *e = fs.fat.p + fid * 8;
    uint32_t start = le32(e), end = le32(e + 4);
    if (end < start || !inside(fs.rom, start, end - start))
        return NULL;
    if (size)
        *size = end - start;
    return fs.rom.p + start;
}

/* ---------------------------------------------------- pc.idx / pc.bin */

typedef struct {
    uint64_t offset, size, extra;   /* bytes in pc.bin */
} PcRef;

/* FileEntry_HashPath (src/main/FileEntry_HashPath.c:3-12): signed chars,
 * 32-bit wrap. */
static uint32_t hash_path(const char *s, uint32_t mask)
{
    uint32_t h = (uint32_t)(int32_t)(signed char)s[0];
    for (s++; *s; s++)
        h = 37u * h + (uint32_t)(int32_t)(signed char)*s;
    return h & (mask - 1);
}

/* FileEntry_ResolvePackedPathInfo (FileEntry.c:310-402) as PcArchive.resolve:
 * 0 and *REF filled, or -1 for no file or a malformed index. */
/* With FFTA2_ROMFS_LOG=FILE in the environment, append every path looked
 * up in pc.idx to FILE (one a line): a way to see which files a run asks
 * for. Lookups that bypass this file's pc_resolve are not logged. */
static void pc_log(const char *path)
{
    static int state;   /* 0 not asked, 1 logging, -1 off */
    static FILE *log;
    if (state == 0) {
        const char *name = getenv("FFTA2_ROMFS_LOG");
        log = name && name[0] ? fopen(name, "a") : NULL;
        state = log ? 1 : -1;
    }
    if (state == 1) {
        fprintf(log, "%s\n", path);
        fflush(log);
    }
}

static int pc_resolve(const char *path, PcRef *ref)
{
    if (!fs.idx.p || !path || !path[0])
        return -1;
    pc_log(path);
    const unsigned char *b = fs.idx.p + 8 + 9 * (uint64_t)hash_path(path, fs.buckets);
    static const unsigned char zero[9];
    if (!memcmp(b, zero, 9))
        return -1;
    uint32_t a = le32(b), w1 = le32(b + 4);
    uint32_t flag = a & 1, off = (a >> 1) & 0x1ffffff, lo = a >> 26;
    uint64_t words = ((uint64_t)(w1 & 0x1ffff) << 6) + lo;
    if (flag == 0) {
        ref->offset = (uint64_t)off << 2;
        ref->size = words << 2;
        ref->extra = (uint64_t)b[8] << 2;
        return 0;
    }
    /* list bucket: OFF is a byte offset into pc.idx (FileEntry.c:356-402) */
    if (!inside(fs.idx, off, 1))
        return -1;
    const unsigned char *idx = fs.idx.p;
    unsigned int count = idx[off];
    uint64_t q = (uint64_t)off + 1;
    size_t plen = strlen(path);
    for (unsigned int j = 0; j < count; j++) {
        uint64_t v0, v, extra;
        if (j == 0) {
            if (!inside(fs.idx, q, 4))
                return -1;
            v0 = le32(idx + q), v = words, extra = b[8];
            q += 4;
        } else {
            if (!inside(fs.idx, q, 12))
                return -1;
            v0 = le32(idx + q), v = le32(idx + q + 4), extra = le32(idx + q + 8);
            q += 12;
        }
        int match = 1;
        for (;;) {
            if (!inside(fs.idx, q, 1))
                return -1;
            unsigned int ch = idx[q];
            if (ch == 0)
                break;
            if (!inside(fs.idx, q + 1, 1))
                return -1;
            unsigned int pos = idx[q + 1];
            if (!(pos < plen && (unsigned char)path[pos] == ch))
                match = 0;
            q += 2;
        }
        q++;
        if (match) {
            ref->offset = v0 << 2;
            ref->size = v << 2;
            ref->extra = extra << 2;
            return 0;
        }
    }
    return -1;
}

static unsigned char *rl8(const unsigned char *src, uint64_t size, unsigned int *out_size);

/* FileEntry.c:263-275: type 8 decodes by header & 0xf0; Huffman is not
 * implemented (no file uses it, compression.md). */
static unsigned char *by_header(const unsigned char *src, uint64_t n, unsigned int *size)
{
    unsigned int k = n ? src[0] & 0xf0 : 0;
    if (k == 0x10)
        return romfs_lz8(src, (unsigned int)n, size);
    if (k == 0x30)
        return rl8(src, n, size);
    if (k == 0x20)
        return NULL;
    return dup_bytes(src, n, size);
}

/* PcArchive.entry_bytes. */
static unsigned char *pc_bytes(const PcRef *r, unsigned int *size)
{
    if (!inside(fs.bin, r->offset, r->size))
        return NULL;
    if (r->extra) {
        if (!inside(fs.bin, r->offset, r->extra))
            return NULL;
        return by_header(fs.bin.p + r->offset, r->extra, size);
    }
    return dup_bytes(fs.bin.p + r->offset, r->size, size);
}

unsigned char *romfs_read(const char *path, unsigned int *size)
{
    if (!fs.rom.p || !path)
        return NULL;
    unsigned int n;
    const unsigned char *p = romfs_file(path, &n);
    if (p)
        return dup_bytes(p, n, size);
    PcRef r;
    if (pc_resolve(path, &r) != 0)
        return NULL;
    return pc_bytes(&r, size);
}

int romfs_open(const unsigned char *rom, unsigned int size)
{
    memset(&fs, 0, sizeof fs);
    if (!rom || size < 0x200)
        return -1;
    uint32_t fnt_off = le32(rom + 0x40), fnt_size = le32(rom + 0x44);
    uint32_t fat_off = le32(rom + 0x48), fat_size = le32(rom + 0x4c);
    Span r = {rom, size};
    if (!inside(r, fnt_off, fnt_size) || !inside(r, fat_off, fat_size))
        return -1;
    fs.rom = r;
    fs.fnt = (Span){rom + fnt_off, fnt_size};
    fs.fat = (Span){rom + fat_off, fat_size};
    unsigned int n;
    const unsigned char *idx = romfs_file("master/pc.idx", &n);
    fs.idx = (Span){idx, n};
    const unsigned char *bin = romfs_file("master/pc.bin", &n);
    fs.bin = (Span){bin, n};
    /* PcArchive.__init__: bucket count a power of two, table inside pc.idx */
    if (idx && bin && fs.idx.n >= 8) {
        fs.buckets = le32(idx);
        if (fs.buckets && !(fs.buckets & (fs.buckets - 1)) && inside(fs.idx, 8, (uint64_t)fs.buckets * 9))
            return 0;
    }
    memset(&fs, 0, sizeof fs);
    return -1;
}

/* ------------------------------------------------------------ idx + pak */

unsigned char *romfs_pak_entry(const char *idx_path, const char *pak_path, int index, unsigned int *size)
{
    if (!fs.rom.p || index < 0)
        return NULL;
    PcRef pak;
    if (!pak_path || pc_resolve(pak_path, &pak) != 0 || !inside(fs.bin, pak.offset, pak.size))
        return NULL;
    unsigned int idx_size;
    unsigned char *idx = romfs_read(idx_path, &idx_size);
    if (!idx)
        return NULL;
    unsigned char *out = NULL;
    /* PakIndex: records of 6 bytes after the scratch word; entry c needs
     * records c and c + 1 (FileEntry.c:467-468) */
    uint64_t records = idx_size >= 16 ? (idx_size - 4) / 6 : 0;
    if ((uint64_t)index + 1 < records) {
        const unsigned char *pa = idx + 4 + 6 * (uint64_t)index, *pb = pa + 6;
        uint32_t a = le32(pa), b = le32(pb);
        uint32_t type = a & 7, off = (a >> 3) & 0xffffff, next = (b >> 3) & 0xffffff;
        uint64_t start = (uint64_t)off << 2;
        Span body = {fs.bin.p + pak.offset, pak.size};
        if (type == 0) {
            /* FileEntry.c:479-481: the size is the distance to the next record */
            if (next >= off && inside(body, start, (uint64_t)(next - off) << 2))
                out = dup_bytes(body.p + start, (uint64_t)(next - off) << 2, size);
        } else if ((type == 1 || type == 2) && start < body.n) {
            /* FileEntry.c:483: (next.sizeLowBits + sizeHighBits) << 7, cut at
             * the pak's end as Pak.read does */
            uint64_t n = ((uint64_t)(b >> 27) + le16(pa + 4)) << 7;
            if (n > body.n - start)
                n = body.n - start;
            out = type == 1 ? romfs_lz8(body.p + start, (unsigned int)n, size) : rl8(body.p + start, n, size);
        }
    }
    free(idx);
    return out;
}

/* ---------------------------------------------------------- compression */

/* MI_UncompressLZ8 (src/main/MI_UncompressLZ8.s:6-53). The output buffer
 * has room for the up to 17 bytes a last copy writes past the size. */
unsigned char *romfs_lz8(const unsigned char *src, unsigned int size, unsigned int *out_size)
{
    if (!src || size < 4)
        return NULL;
    uint64_t want = le32(src) >> 8, have = 0, p = 4;
    unsigned char *out = malloc((size_t)want + 18);
    if (!out)
        return NULL;
    int64_t rem = (int64_t)want;
    while (rem > 0) {
        if (p >= size)
            goto bad;
        unsigned int flags = src[p++];
        for (int bit = 0; bit < 8; bit++) {
            if (flags & 0x80) {
                if (size - p < 2)
                    goto bad;
                unsigned int b0 = src[p], b1 = src[p + 1];
                p += 2;
                unsigned int n = (b0 >> 4) + 3, d = ((b0 & 0xf) << 8 | b1) + 1;
                if (d > have)
                    goto bad;
                for (unsigned int k = 0; k < n; k++, have++)
                    out[have] = out[have - d];
                rem -= n;
            } else {
                if (p >= size)
                    goto bad;
                out[have++] = src[p++];
                rem -= 1;
            }
            if (rem <= 0)
                break;
            flags = (flags << 1) & 0xff;
        }
    }
    if (out_size)
        *out_size = (unsigned int)want;
    return out;
bad:
    free(out);
    return NULL;
}

/* MI_UncompressRL8 (src/main/MI_UncompressRL8.s:6-38). Room for the up to
 * 129 bytes a last run writes past the size. */
static unsigned char *rl8(const unsigned char *src, uint64_t size, unsigned int *out_size)
{
    if (!src || size < 4)
        return NULL;
    uint64_t want = le32(src) >> 8, have = 0, p = 4;
    unsigned char *out = malloc((size_t)want + 131);
    if (!out)
        return NULL;
    while (have < want) {
        if (p >= size)
            goto bad;
        unsigned int f = src[p++];
        if (f & 0x80) {
            if (p >= size)
                goto bad;
            memset(out + have, src[p++], (f & 0x7f) + 3);
            have += (f & 0x7f) + 3;
        } else {
            unsigned int k = (f & 0x7f) + 1;
            if (size - p < k)
                goto bad;
            memcpy(out + have, src + p, k);
            p += k;
            have += k;
        }
    }
    if (out_size)
        *out_size = (unsigned int)want;
    return out;
bad:
    free(out);
    return NULL;
}
