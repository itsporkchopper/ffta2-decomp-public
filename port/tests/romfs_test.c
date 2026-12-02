/* The ROM reader (port/ui/romfs.c) against tools/native/romfs_oracle.py,
 * and on truncated and corrupted images, which must give NULL, never a
 * read outside the image (run under AddressSanitizer).
 *   romfs_test ORACLE.tsv ROM */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
#include <CommonCrypto/CommonDigest.h>

#include "romfs.h"

static int failures;
#define CHECK(cond) do { if (!(cond)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #cond); failures++; } } while (0)

typedef struct {
    char kind[8];
    char path[256];
    long size;          /* -1: NULL expected */
    char sha1[41];
} Row;

static Row rows[1024];
static int nrows;

enum { STRICT, NULL_OR_EQUAL, MUST_BE_NULL, NO_CRASH };

static void sha1_hex(const unsigned char *data, unsigned int size, char *out)
{
    unsigned char md[CC_SHA1_DIGEST_LENGTH];
    CC_SHA1(data, size, md);
    for (int i = 0; i < CC_SHA1_DIGEST_LENGTH; i++)
        sprintf(out + 2 * i, "%02x", md[i]);
}
#pragma clang diagnostic pop

static unsigned char *load(const char *path, unsigned int *size)
{
    FILE *f = fopen(path, "rb");
    if (!f)
        return NULL;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    unsigned char *buf = malloc(n ? n : 1);
    if (fread(buf, 1, n, f) != (size_t)n) {
        free(buf);
        fclose(f);
        return NULL;
    }
    fclose(f);
    *size = (unsigned int)n;
    return buf;
}

/* An exact-size heap copy of the first N bytes, so ASan sees any read past it. */
static unsigned char *copy_of(const unsigned char *rom, unsigned int n)
{
    unsigned char *c = malloc(n);
    memcpy(c, rom, n);
    return c;
}

static int read_rows(const char *path)
{
    FILE *f = fopen(path, "r");
    if (!f)
        return -1;
    char line[512];
    while (fgets(line, sizeof line, f) && nrows < (int)(sizeof rows / sizeof rows[0])) {
        Row *r = &rows[nrows];
        char *tab1 = strchr(line, '\t'), *colon = strchr(line, ':');
        if (!tab1 || !colon || colon > tab1)
            continue;
        char *tab2 = strchr(tab1 + 1, '\t');
        if (!tab2)
            continue;
        *colon = *tab1 = *tab2 = 0;
        snprintf(r->kind, sizeof r->kind, "%s", line);
        snprintf(r->path, sizeof r->path, "%s", colon + 1);
        r->size = tab1[1] == '-' ? -1 : strtol(tab1 + 1, NULL, 10);
        snprintf(r->sha1, sizeof r->sha1, "%.40s", tab2 + 1);
        nrows++;
    }
    fclose(f);
    return nrows;
}

/* Whether DATA (SIZE bytes, or NULL) is what row R expects under MODE. */
static int judge(const Row *r, const unsigned char *data, unsigned int size, int mode)
{
    if (mode == NO_CRASH)
        return 1;
    if (!data)
        return r->size < 0 || mode != STRICT;
    if (mode == MUST_BE_NULL || r->size < 0 || (long)size != r->size)
        return 0;
    char hex[41];
    sha1_hex(data, size, hex);
    return strcmp(hex, r->sha1) == 0;
}

static void split_pak(const char *spec, char *idx, char *pak, int *index)
{
    const char *a = strchr(spec, '|'), *b = a ? strchr(a + 1, '|') : NULL;
    if (!a || !b) {
        idx[0] = pak[0] = 0;
        *index = -1;
        return;
    }
    snprintf(idx, 256, "%.*s", (int)(a - spec), spec);
    snprintf(pak, 256, "%.*s", (int)(b - a - 1), a + 1);
    *index = atoi(b + 1);
}

/* Check every row of KIND (NULL: all) under MODE; returns rows that pass. */
static int check_rows(const char *kind, int mode, const char *label)
{
    int pass = 0, seen = 0;
    for (int i = 0; i < nrows; i++) {
        const Row *r = &rows[i];
        if (kind && strcmp(r->kind, kind))
            continue;
        seen++;
        unsigned int size = 0;
        int ok = 1;
        if (!strcmp(r->kind, "nitro")) {
            const unsigned char *d = romfs_file(r->path, &size);
            ok = judge(r, d, size, mode);
            if (r->size >= 0) {     /* a NitroFS miss falls through to pc.idx */
                unsigned char *c = romfs_read(r->path, &size);
                ok &= judge(r, c, size, mode);
                free(c);
            }
        } else if (!strcmp(r->kind, "pc")) {
            unsigned char *c = romfs_read(r->path, &size);
            ok = judge(r, c, size, mode);
            free(c);
        } else {
            char idx[256], pak[256];
            int index;
            split_pak(r->path, idx, pak, &index);
            unsigned char *c = romfs_pak_entry(idx, pak, index, &size);
            if (!strcmp(r->kind, "lz8") && c) {
                unsigned int n = 0;
                unsigned char *d = romfs_lz8(c, size, &n);
                free(c);
                c = d;
                size = n;
            }
            ok = judge(r, c, size, mode);
            free(c);
        }
        if (ok)
            pass++;
        else
            printf("FAIL %s: %s:%s\n", label, r->kind, r->path);
    }
    failures += seen - pass;
    return pass;
}

static size_t find(const unsigned char *hay, size_t n, const unsigned char *needle, size_t m)
{
    for (size_t i = 0; m <= n && i <= n - m; i++)
        if (!memcmp(hay + i, needle, m))
            return i;
    return (size_t)-1;
}

static void put32(unsigned char *p, uint32_t v)
{
    p[0] = v, p[1] = v >> 8, p[2] = v >> 16, p[3] = v >> 24;
}

/* Every pc.idx bucket of IMG (pc.idx at IDX, IDX_SIZE bytes) set to A, B, C. */
static void fill_buckets(unsigned char *img, size_t idx, unsigned int idx_size, uint32_t a, uint32_t b, unsigned char c)
{
    uint32_t n = img[idx] | img[idx + 1] << 8 | img[idx + 2] << 16 | (uint32_t)img[idx + 3] << 24;
    for (uint32_t i = 0; i < n && 17 + 9 * (size_t)i <= idx_size; i++) {
        unsigned char *q = img + idx + 8 + 9 * i;
        put32(q, a);
        put32(q + 4, b);
        q[8] = c;
    }
}

static uint32_t lcg_state;
static uint32_t lcg(void)
{
    lcg_state = lcg_state * 1103515245u + 12345u;
    return lcg_state >> 8;
}

static void lz8_cases(void)
{
    static const unsigned char good[] = {0x10, 4, 0, 0, 0x40, 'a', 0xf0, 0x00};   /* 'a', copy 18 at distance 1 */
    static const unsigned char far[] = {0x10, 4, 0, 0, 0x80, 0x00, 0x05};          /* copy from before the output */
    static const unsigned char cut[] = {0x10, 8, 0, 0, 0x00, 'a', 'b'};             /* input ends early */
    static const unsigned char half[] = {0x10, 8, 0, 0, 0x40, 'a', 0x00};           /* copy token cut in half */
    static const unsigned char head[] = {0x10, 1, 0};
    static const unsigned char empty[] = {0x10, 0, 0, 0};
    struct { const unsigned char *s; unsigned int n; int ok; unsigned int out; } cases[] = {
        {good, sizeof good, 1, 4}, {far, sizeof far, 0, 0}, {cut, sizeof cut, 0, 0},
        {half, sizeof half, 0, 0}, {head, sizeof head, 0, 0}, {empty, sizeof empty, 1, 0},
    };
    for (unsigned int i = 0; i < sizeof cases / sizeof cases[0]; i++) {
        unsigned char *src = copy_of(cases[i].s, cases[i].n);
        unsigned int n = 99;
        unsigned char *out = romfs_lz8(src, cases[i].n, &n);
        CHECK((out != NULL) == cases[i].ok);
        if (out && cases[i].ok)
            CHECK(n == cases[i].out);
        if (i == 0 && out)
            CHECK(!memcmp(out, "aaaa", 4));
        free(out);
        free(src);
    }
    CHECK(romfs_lz8(NULL, 0, NULL) == NULL);
}

int main(int argc, char **argv)
{
    if (argc != 3) {
        fprintf(stderr, "usage: romfs_test ORACLE.tsv ROM\n");
        return 2;
    }
    if (read_rows(argv[1]) <= 0) {
        fprintf(stderr, "no rows in %s\n", argv[1]);
        return 2;
    }
    unsigned int rom_size;
    unsigned char *rom = load(argv[2], &rom_size);
    if (!rom) {
        fprintf(stderr, "cannot read %s\n", argv[2]);
        return 2;
    }

    lz8_cases();
    CHECK(romfs_open(NULL, 0) != 0);
    CHECK(romfs_read("menu/font/fontpalette.bin", NULL) == NULL);

    /* the whole ROM against the oracle */
    CHECK(romfs_open(rom, rom_size) == 0);
    int pass = check_rows(NULL, STRICT, "rom");
    printf("romfs: %d of %d oracle rows match\n", pass, nrows);
    unsigned int idx_size = 0, bin_size = 0;
    const unsigned char *idx = romfs_file("master/pc.idx", &idx_size);
    const unsigned char *bin = romfs_file("master/pc.bin", &bin_size);
    CHECK(idx && bin);
    if (!idx || !bin)
        return 1;
    size_t idx_off = idx - rom, bin_off = bin - rom;
    unsigned int face_idx_size = 0;
    unsigned char *face_idx = romfs_read("menu/face_rom/face_rom.idx", &face_idx_size);
    CHECK(face_idx != NULL);

    /* truncated images: open fails, or reads give the right bytes or NULL */
    unsigned int cuts[] = {0, 0x200, 1u << 20, (unsigned int)(bin_off + bin_size / 2), (unsigned int)(idx_off + idx_size - 1)};
    for (unsigned int i = 0; i < sizeof cuts / sizeof cuts[0]; i++) {
        unsigned char *img = copy_of(rom, cuts[i] ? cuts[i] : 1);
        if (romfs_open(img, cuts[i]) != 0)
            check_rows(NULL, MUST_BE_NULL, "truncated, open failed");
        else
            check_rows(NULL, NULL_OR_EQUAL, "truncated");
        free(img);
    }

    /* the image cut right after pc.idx: pc.idx is the last thing in it */
    unsigned int end = (unsigned int)(idx_off + idx_size);
    unsigned char *img = copy_of(rom, end);
    CHECK(romfs_open(img, end) == 0);
    check_rows("pc", STRICT, "cut after pc.idx");
    check_rows("pak", STRICT, "cut after pc.idx");

    /* every bucket a one-file entry running far past pc.bin */
    fill_buckets(img, idx_off, idx_size, ((bin_size / 4 - 1) & 0x1ffffff) << 1 | 0x3fu << 26, 0x1ffff, 0);
    CHECK(romfs_open(img, end) == 0);
    check_rows("pc", MUST_BE_NULL, "oversize buckets");
    check_rows("pak", MUST_BE_NULL, "oversize buckets");
    CHECK(romfs_file("master/pc.bin", NULL) != NULL);
    /* every bucket a list outside pc.idx */
    fill_buckets(img, idx_off, idx_size, 0x1ffffffu << 1 | 1, 0, 0);
    CHECK(romfs_open(img, end) == 0);
    check_rows("pc", MUST_BE_NULL, "list past pc.idx");
    /* every bucket a list starting at pc.idx's last byte, which claims 255 sub-entries */
    fill_buckets(img, idx_off, idx_size, (idx_size - 1) << 1 | 1, 0, 0);
    img[idx_off + idx_size - 1] = 0xff;
    CHECK(romfs_open(img, end) == 0);
    check_rows("pc", MUST_BE_NULL, "list at pc.idx end");
    /* every bucket a type-8 (compressed) one-file entry whose read runs past pc.bin */
    fill_buckets(img, idx_off, idx_size, ((bin_size / 4 - 2) & 0x1ffffff) << 1 | 1u << 26, 0, 0xff);
    CHECK(romfs_open(img, end) == 0);
    check_rows("pc", MUST_BE_NULL, "type 8 past pc.bin");
    free(img);

    /* face_rom.idx records pointing outside face.pak, or backwards */
    img = copy_of(rom, end);
    size_t at = face_idx ? find(img + bin_off, bin_size, face_idx, face_idx_size) : (size_t)-1;
    CHECK(at != (size_t)-1);
    if (at != (size_t)-1) {
        unsigned char *rec = img + bin_off + at;
        unsigned int nrec = (face_idx_size - 4) / 6;
        for (unsigned int i = 0; i < nrec; i++)
            put32(rec + 4 + 6 * i, (0xfff000u + i) << 3);   /* type 0, past the pak */
        CHECK(romfs_open(img, end) == 0);
        check_rows("pak", MUST_BE_NULL, "pak offsets past the pak");
        for (unsigned int i = 0; i < nrec; i++)
            put32(rec + 4 + 6 * i, (nrec - i) << 3);         /* type 0, backwards */
        check_rows("pak", MUST_BE_NULL, "pak offsets backwards");
        for (unsigned int i = 0; i < nrec; i++) {
            put32(rec + 4 + 6 * i, i << 3 | 1);               /* type 1 (LZ8), huge size */
            rec[8 + 6 * i] = rec[9 + 6 * i] = 0xff;
        }
        check_rows("pak", NO_CRASH, "pak lz8 garbage");
        for (unsigned int i = 0; i < nrec; i++)
            put32(rec + 4 + 6 * i, i << 3 | 2);               /* type 2 (RL8) */
        check_rows("pak", NO_CRASH, "pak rl8 garbage");
    }
    free(img);

    /* random corruption of pc.idx, of the FNT/FAT, then of the header */
    size_t fnt_off = rom[0x40] | rom[0x41] << 8 | rom[0x42] << 16 | (size_t)rom[0x43] << 24;
    size_t fat_end = (rom[0x48] | rom[0x49] << 8 | rom[0x4a] << 16 | (size_t)rom[0x4b] << 24)
        + (rom[0x4c] | rom[0x4d] << 8 | rom[0x4e] << 16 | (size_t)rom[0x4f] << 24);
    CHECK(fnt_off < fat_end && fat_end <= end);
    for (uint32_t seed = 1; seed <= 32 && fnt_off < fat_end && fat_end <= end; seed++) {
        img = copy_of(rom, end);
        lcg_state = seed;
        size_t lo = idx_off, span = idx_size;
        if (seed > 16)
            lo = fnt_off, span = fat_end - fnt_off;
        if (seed > 28)
            lo = 0x20, span = 0x40;
        for (int k = 0; k < 256; k++)
            img[lo + lcg() % span] = (unsigned char)lcg();
        if (romfs_open(img, end) == 0)
            check_rows(NULL, NO_CRASH, "random corruption");
        free(img);
    }

    free(face_idx);
    free(rom);
    printf("%s (%d failures)\n", failures ? "FAIL" : "PASS", failures);
    return failures != 0;
}
