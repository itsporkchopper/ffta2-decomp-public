/* Event message text (kit_event_text.h). The table reads mirror
 * tools/ffta2text.py parse_table and port/ui/text.c text_message. */
#include "kit_event_text.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "kit.h"
#include "romfs.h"

static unsigned int rd16(const unsigned char *p) { return p[0] | p[1] << 8; }
static unsigned int rd32(const unsigned char *p) { return p[0] | p[1] << 8 | p[2] << 16 | (unsigned int)p[3] << 24; }

/* Record INDEX's text, or NULL: the record inside SIZE, a length of at
 * least 1 (the terminator) and its text inside SIZE. */
static const unsigned char *record(const unsigned char *t, unsigned int size, unsigned int index, int *length)
{
    if (2 + 10ull * index + 10 > size)
        return NULL;
    const unsigned char *r = t + 2 + 10 * index;
    unsigned long long len = rd32(r), off = rd32(r + 4);
    if (len < 1 || off > size || len > size - off)
        return NULL;
    if (length)
        *length = (int)(len - 1);
    return t + off;
}

int kit_event_table_count(const unsigned char *table, unsigned int size)
{
    if (!table || size < 2)
        return -1;
    unsigned int n = rd16(table);   /* MsgGroupEventMessageRuntime.c:433, :334 */
    for (unsigned int i = 0; i < n; i++)
        if (!record(table, size, i, NULL))
            return -1;
    return (int)n;
}

const unsigned char *kit_event_table_message(const unsigned char *table, unsigned int size, int index, int *length)
{
    if (length)
        *length = 0;
    if (!table || size < 2 || index < 0 || (unsigned int)index >= rd16(table))
        return NULL;
    int len = 0;
    const unsigned char *s = record(table, size, (unsigned int)index, &len);
    if (s && length)
        *length = len;
    return s;
}

/* ------------------------------------------------------- from the ROM */

typedef struct {
    unsigned char *data;
    unsigned int size;
    int count;      /* messages, or -1 */
    int tried;
} File;

/* One language's files as read from one opened ROM. A cache is never
 * freed: another kit_open starts a new one and keeps the old reachable,
 * so bytes already handed out stay valid. */
typedef struct Cache {
    unsigned int opened;
    int files;      /* -1 when the idx does not read */
    File *file;
    struct Cache *older;
} Cache;

static Cache *caches[KIT_LANGUAGES];

static void paths(int lang, char *idx, char *pak)
{
    snprintf(idx, 48, "event/rom/ev_msg%d_rom.idx", lang);
    snprintf(pak, 48, "event/rom/ev_msg%d.pak", lang);
}

static Cache *cache(int lang)
{
    if (lang < 0 || lang >= KIT_LANGUAGES || !kit_ready())
        return NULL;
    Cache *c = caches[lang];
    if (c && c->opened == kit_open_count())
        return c;
    c = calloc(1, sizeof *c);
    if (!c)
        return NULL;
    c->opened = kit_open_count();
    c->files = -1;
    c->older = caches[lang];
    caches[lang] = c;
    char idx[48], pak[48];
    paths(lang, idx, pak);
    unsigned int size = 0;
    unsigned char *d = romfs_read(idx, &size);
    /* records of 6 bytes after the scratch word; entry c needs c and c + 1
     * (FileEntry.c:467-468; romfs.c romfs_pak_entry) */
    if (d && size >= 16) {
        int n = (int)((size - 4) / 6) - 1;
        c->file = calloc((size_t)n, sizeof *c->file);
        if (c->file) {
            c->files = n;
            for (int i = 0; i < n; i++) {
                int type = d[4 + 6 * i] & 7;
                /* types 5-7 never reach the destination buffer (FileEntry.c:217-221,
                 * :231-234; archive.md:175-178): no file */
                if (type > 4)
                    c->file[i].tried = 1, c->file[i].count = 0;
            }
        }
    }
    free(d);
    return c;
}

static File *file_of(int lang, int file)
{
    Cache *c = cache(lang);
    if (!c || file < 0 || file >= c->files)
        return NULL;
    File *f = &c->file[file];
    if (!f->tried) {
        char idx[48], pak[48];
        paths(lang, idx, pak);
        f->tried = 1;
        f->data = romfs_pak_entry(idx, pak, file, &f->size);
        if (!f->data)
            f->count = -1;
        else if (f->size == 0)
            f->count = 0;   /* EventScriptArchiveResources.c:113-124: no bytes, no messages */
        else
            f->count = kit_event_table_count(f->data, f->size);
    }
    return f;
}

int kit_event_file_count(int lang)
{
    Cache *c = cache(lang);
    return c ? c->files : -1;
}

int kit_event_message_count(int lang, int file)
{
    File *f = file_of(lang, file);
    return f ? f->count : -1;
}

const unsigned char *kit_event_message(int lang, int file, int index, int *length)
{
    if (length)
        *length = 0;
    File *f = file_of(lang, file);
    if (!f || f->count <= 0 || index < 0 || index >= f->count)
        return NULL;
    return kit_event_table_message(f->data, f->size, index, length);
}

/* ------------------------------------------------- quest, rumour, notice */

static int book_paths(KitBook book, int lang, char *idx, char *pak)
{
    static const char *const names[KIT_BOOK_COUNT] = {"JH_questtext", "JH_uwasatext", "JH_freepapermes"};
    if (book < 0 || book >= KIT_BOOK_COUNT || lang < 0 || lang > 3)
        return -1;
    snprintf(idx, 64, "system/rom/%s_rom_%d.idx", names[book], lang);
    snprintf(pak, 64, "system/rom/%s_%d.pak", names[book], lang);
    return 0;
}

int kit_book_entry_count(KitBook book, int lang)
{
    char idx[64], pak[64];
    if (book_paths(book, lang, idx, pak) != 0)
        return -1;
    unsigned int size = 0;
    unsigned char *d = romfs_read(idx, &size);
    /* as kit_event_file_count: 6-byte records after the scratch word, entry c needs c and c + 1 */
    int n = d && size >= 16 ? (int)((size - 4) / 6) - 1 : -1;
    free(d);
    return n;
}

/* ENTRY's bytes (caller frees) with the table two bytes in; NULL and *COUNT -1 or 0. */
static unsigned char *book_entry(KitBook book, int lang, int entry, unsigned int *size, int *count)
{
    char idx[64], pak[64];
    *count = -1, *size = 0;
    if (book_paths(book, lang, idx, pak) != 0 || entry < 0 || entry >= kit_book_entry_count(book, lang))
        return NULL;
    unsigned char *d = romfs_pak_entry(idx, pak, entry, size);
    if (!d || *size == 0) {
        /* an entry with no bytes has no messages; one that does not read is an error unless its type holds no file */
        *count = d ? 0 : -1;
        free(d);
        return NULL;
    }
    *count = *size > 2 ? kit_event_table_count(d + 2, *size - 2) : -1;
    if (*count <= 0) {
        free(d);
        return NULL;
    }
    return d;
}

int kit_book_message_count(KitBook book, int lang, int entry)
{
    unsigned int size;
    int count;
    free(book_entry(book, lang, entry, &size, &count));
    return count;
}

int kit_book_message(KitBook book, int lang, int entry, int index, unsigned char *out, int out_size)
{
    unsigned int size;
    int count, length = 0, result = -1;
    unsigned char *d = book_entry(book, lang, entry, &size, &count);
    if (!d)
        return -1;
    const unsigned char *m = out && index >= 0 && index < count ? kit_event_table_message(d + 2, size - 2, index, &length) : NULL;
    if (m && length >= 0 && length + 1 <= out_size) {
        memcpy(out, m, (size_t)length + 1);
        result = length;
    }
    free(d);
    return result;
}
