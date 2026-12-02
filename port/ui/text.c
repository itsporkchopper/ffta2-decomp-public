/* The game's English message tables and an ASCII encoder; see text.h.
 * Mirrors tools/ffta2text.py (parse_table) and Msg_GetString. */
#include "text.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "romfs.h"

/* JD_message for language 0 (gMsgRomIndexPathFmt and gMsgPakPathFmt with
 * Language_GetResourceIndex() = 0, MsgGroupEventMessageRuntime.c:120, :211). */
enum { MAX_TABLES = 0x2f * 2 };     /* the game has 0x2f group slots (:96-102); the pak 55 entries */
enum { LANGUAGES = 4 };

static struct {
    unsigned char *data;
    unsigned int size;
    int tried;
} all_tables[LANGUAGES][MAX_TABLES], *tables = all_tables[0];
static int language;

int text_set_language(int index)
{
    if (index < 0 || index >= LANGUAGES)
        return -1;
    language = index;
    tables = all_tables[index];
    return 0;
}

static unsigned int le16(const unsigned char *p) { return p[0] | p[1] << 8; }
static unsigned int le32(const unsigned char *p) { return p[0] | p[1] << 8 | p[2] << 16 | (unsigned int)p[3] << 24; }

const unsigned char *text_message(int table, int id, int *length)
{
    if (table < 0 || table >= MAX_TABLES || id < 0)
        return NULL;
    if (!tables[table].tried) {
        char idx[48], pak[48];
        snprintf(idx, sizeof idx, "system/rom/JD_message_rom_%d.idx", language);
        snprintf(pak, sizeof pak, "system/rom/JD_message_%d.pak", language);
        tables[table].data = romfs_pak_entry(idx, pak, table, &tables[table].size);
        tables[table].tried = tables[table].data != NULL;
    }
    const unsigned char *t = tables[table].data;
    unsigned long long size = tables[table].size;
    /* u16 count; record i at 2 + 10 * i: u32 length (terminator included),
     * u32 offset (MsgGroupEventMessageRuntime.c:433-437, :476-477) */
    if (!t || size < 2 || (unsigned int)id >= le16(t) || 2 + 10ull * id + 10 > size)
        return NULL;
    const unsigned char *r = t + 2 + 10 * id;
    unsigned long long len = le32(r), off = le32(r + 4);
    if (len < 1 || off > size || len > size - off)
        return NULL;
    if (length)
        *length = (int)(len - 1);
    return t + off;
}

/* gTextAsciiSymbolEncodingMap as the encoder reads it: entry + 1
 * (TextEncodingAndInlineGraphics.c:110-118; text.md, Glyphs). */
static const struct { char ascii; unsigned char glyph; } symbols[] = {
    {' ', 0x01}, {'!', 0x73}, {'?', 0x74}, {'%', 0x76}, {'.', 0x7f},
    {':', 0x81}, {'(', 0x86}, {')', 0x87}, {'-', 0x8d},
};

/* Glyph byte of ASCII C from the ROM's character list, or 0. */
static unsigned int listed(int c)
{
    static unsigned char *list;
    static unsigned int size;
    static int tried;
    if (!tried) {
        list = romfs_read("menu/font/UseMoji_table.bin", &size);
        tried = list != NULL;
    }
    if (!list)
        return 0;
    /* UTF-8 after a byte-order mark; character i is glyph i + 1 */
    unsigned int i = size >= 3 && list[0] == 0xef && list[1] == 0xbb && list[2] == 0xbf ? 3 : 0;
    for (unsigned int glyph = 1; i < size && list[i] != 0 && glyph < 0xc0; glyph++) {
        if (list[i] == c)
            return glyph;
        unsigned int lead = list[i];
        i += lead < 0x80 ? 1 : lead < 0xe0 ? 2 : lead < 0xf0 ? 3 : 4;
    }
    return 0;
}

static unsigned int encode_char(int c)
{
    if (c >= 'A' && c <= 'Z')
        return c - 0x3f;                    /* TextEncodingAndInlineGraphics.c:102 */
    if (c >= 'a' && c <= 'z')
        return c - 0x45;                    /* :101 */
    if (c >= '0' && c <= '9')
        return c - '0' + 0x67;              /* :96 */
    for (unsigned int i = 0; i < sizeof symbols / sizeof symbols[0]; i++)
        if (symbols[i].ascii == c)
            return symbols[i].glyph;
    unsigned int g = c > 0x20 && c < 0x7f ? listed(c) : 0;
    return g ? g : 0x74;                    /* :118 */
}

int text_encode_ascii(const char *ascii, unsigned char *out, int capacity)
{
    if (!ascii || capacity < 0)
        return -1;
    int n = 0;
    for (; *ascii; ascii++) {
        if (*ascii == '\n') {
            if (capacity - n < 2)
                return -1;
            out[n++] = 0xc0;                /* code 0, line end (Text_MakeControlCode, :123) */
            out[n++] = 0;
            continue;
        }
        if (capacity - n < 1)
            return -1;
        out[n++] = (unsigned char)encode_char((unsigned char)*ascii);
    }
    return n;
}
