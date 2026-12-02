#include "kit.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "art.h"
#include "dsl.h"
#include "font.h"
#include "text.h"
#include "kit_text.h"
#include "romfs.h"

static const unsigned char *image;
static unsigned int image_size;
static unsigned char *owned;
static int ready;
static unsigned int opens;

static unsigned int le32(const unsigned char *p)
{
    return p[0] | p[1] << 8 | p[2] << 16 | (unsigned int)p[3] << 24;
}

unsigned int kit_open_count(void)
{
    return opens;
}

int kit_open_memory(const unsigned char *rom, unsigned int size)
{
    ready = 0;
    opens++;
    image = rom, image_size = size;
    /* romfs_open first, always: it forgets the previous image even when
     * this one is too small to read */
    if (romfs_open(rom, size) != 0 || !rom || size < 0x200) {
        fprintf(stderr, "kit: the ROM image has no readable file system\n");
        return -1;
    }
    if (font_load() != 0) {
        fprintf(stderr, "kit: the ROM's font did not load\n");
        return -1;
    }
    kit_text_install_inline_graphics();
    ready = 1;
    return 0;
}

int kit_open(const char *path)
{
    FILE *f = path ? fopen(path, "rb") : NULL;
    if (!f) {
        fprintf(stderr, "kit: cannot open %s\n", path ? path : "(no path)");
        return -1;
    }
    long size = -1;
    if (fseek(f, 0, SEEK_END) == 0)
        size = ftell(f);
    unsigned char *data = size > 0 && size < (1L << 30) && fseek(f, 0, SEEK_SET) == 0 ? malloc((size_t)size) : NULL;
    int ok = data && fread(data, 1, (size_t)size, f) == (size_t)size;
    fclose(f);
    if (!ok) {
        fprintf(stderr, "kit: cannot read %s\n", path);
        free(data);
        return -1;
    }
    free(owned);
    owned = data;
    return kit_open_memory(data, (unsigned int)size);
}

int kit_ready(void) { return ready; }

const unsigned char *kit_static(unsigned int address, unsigned int size)
{
    if (!image || image_size < 0x200)
        return NULL;
    unsigned long long offset = le32(image + 0x20), base = le32(image + 0x28), length = le32(image + 0x2c);
    if (address < base || (unsigned long long)address + size > base + length)
        return NULL;
    unsigned long long at = offset + (address - base);
    if (at + size > image_size)
        return NULL;
    return image + at;
}

const char *kit_static_string(unsigned int address)
{
    for (unsigned int n = 0; n < 64; n++) {
        const unsigned char *p = kit_static(address + n, 1);
        if (!p)
            return NULL;
        if (!*p)
            return n ? (const char *)kit_static(address, n + 1) : NULL;
    }
    return NULL;
}

static unsigned short *colors;
static int ncolors = -1;

static void load_colors(void)
{
    if (ncolors >= 0)
        return;
    unsigned int size = 0;
    unsigned char *d = romfs_read("menu/dst_bin/menu_color.bin", &size);
    ncolors = 0;
    if (d && size >= 2 && (colors = malloc(size / 2 * sizeof *colors)) != NULL) {
        ncolors = (int)(size / 2);
        for (int i = 0; i < ncolors; i++)
            colors[i] = (unsigned short)(d[2 * i] | d[2 * i + 1] << 8);
    }
    free(d);
}

int kit_color_count(void)
{
    load_colors();
    return ncolors;
}

unsigned int kit_color555(int index)
{
    load_colors();
    return index >= 0 && index < ncolors ? colors[index] : 0;
}

unsigned int kit_color(int index)
{
    return ui_rgb555(kit_color555(index));
}

unsigned int kit_as_tint(unsigned int color)
{
    unsigned int a = color >> 24;
    if (a == 0)
        return 0;
    unsigned int out = a << 24;
    for (int shift = 0; shift < 24; shift += 8) {
        unsigned int v = ((color >> shift) & 255) * 255 / a;
        out |= (v > 255 ? 255 : v) << shift;
    }
    return out;
}

static int language;

int kit_set_language(int index)
{
    if (art_set_language(index) != 0 || dsl_set_language(index) != 0 || text_set_language(index) != 0)
        return -1;
    language = index;
    return 0;
}

int kit_language(void)
{
    return language;
}
