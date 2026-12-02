/* Event message text (kit_event_text.h) against tools/ffta2text.py.
 * kit_event_text_test ROM OUTDIR ORACLE: ORACLE is the table
 * kit_event_text_test.sh has ffta2text.py write (N files of a language,
 * F a file's entry type and message count, M a message's byte length,
 * CRC-32 and page ends). Every file and message of the four languages is
 * compared; then the kit's text layout over each message, bad indices,
 * truncated copies, and one message drawn as a PNG. No message bytes or
 * text are printed. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>

#include "kit.h"
#include "kit_event_text.h"
#include "kit_text.h"
#include "romfs.h"

static int checks, failures;

#define CHECK(cond, ...) \
    do { \
        checks++; \
        if (!(cond)) { \
            failures++; \
            if (failures <= 30) { \
                printf("FAIL %s:%d: ", __FILE__, __LINE__); \
                printf(__VA_ARGS__); \
                printf("\n"); \
            } \
        } \
    } while (0)

static Canvas canvas;

static unsigned char *copy(const unsigned char *d, unsigned int n)
{
    unsigned char *c = malloc(n ? n : 1);
    if (c && n)
        memcpy(c, d, n);
    return c;
}

static int same_info(KitTextInfo a, KitTextInfo b)
{
    return a.w == b.w && a.h == b.h && a.lines == b.lines && a.units == b.units && a.pages == b.pages;
}

int main(int argc, char **argv)
{
    if (argc < 4) {
        printf("usage: kit_event_text_test ROM OUTDIR ORACLE\n");
        return 2;
    }
    int length = -1;
    CHECK(kit_event_file_count(KIT_US) == -1 && kit_event_message_count(KIT_US, 0) == -1, "no ROM: counts");
    CHECK(kit_event_message(KIT_US, 0, 0, &length) == NULL && length == 0, "no ROM: message");

    if (kit_open(argv[1]) != 0) {
        printf("kit_event_text_test: cannot open %s\n", argv[1]);
        return 1;
    }
    FILE *f = fopen(argv[3], "r");
    if (!f) {
        printf("kit_event_text_test: no oracle %s\n", argv[3]);
        return 1;
    }
    KitTextStyle style = kit_text_style(KIT_INK_MESSAGE, KIT_LEFT);
    int ofiles[KIT_LANGUAGES] = {0}, omessages[KIT_LANGUAGES] = {0}, layouts = 0;
    int pick_lang = -1, pick_file = -1, pick_index = -1;
    int code_count[32] = {0}, alias = 0, ends_code1 = 0;
    char line[256];
    while (fgets(line, sizeof line, f)) {
        int lang, file, a, b, c;
        unsigned int crc;
        if (line[0] == 'N' && sscanf(line, "N %d %d", &lang, &a) == 2) {
            CHECK(kit_event_file_count(lang) == a, "language %d: %d files (tool %d)", lang, kit_event_file_count(lang), a);
            if (lang >= 0 && lang < KIT_LANGUAGES)
                ofiles[lang] = a;
        } else if (line[0] == 'F' && sscanf(line, "F %d %d %d %d", &lang, &file, &a, &b) == 4) {
            int n = kit_event_message_count(lang, file);
            CHECK(n == b, "language %d file %d (type %d): %d messages (tool %d)", lang, file, a, n, b);
        } else if (line[0] == 'M' && sscanf(line, "M %d %d %d %d %u %d", &lang, &file, &a, &b, &crc, &c) == 6) {
            if (lang >= 0 && lang < KIT_LANGUAGES)
                omessages[lang]++;
            const unsigned char *m = kit_event_message(lang, file, a, &length);
            CHECK(m != NULL, "language %d file %d message %d", lang, file, a);
            if (!m)
                continue;
            CHECK(length + 1 == b, "language %d file %d message %d: %d bytes (tool %d)", lang, file, a, length + 1, b);
            CHECK(length + 1 == b && (unsigned int)crc32(0, m, (unsigned int)b) == crc,
                  "language %d file %d message %d: bytes differ from ffta2text", lang, file, a);
            /* the kit's layout over the record (as kit_text_message passes
             * it) and over LENGTH bytes agree, with a page per code 1 */
            KitTextInfo whole = kit_text_measure(m, length + 1, 0, &style);
            KitTextInfo cut = kit_text_measure(m, length, 0, &style);
            CHECK(same_info(whole, cut), "language %d file %d message %d: LENGTH and LENGTH + 1 lay out alike", lang,
                  file, a);
            CHECK(whole.pages == c, "language %d file %d message %d: %d pages (tool %d page ends)", lang, file, a,
                  whole.pages, c);
            layouts++;
            /* the control codes, and how the message ends (code 1, arg 0) */
            int i = 0, last = -1;
            while (i <= length && m[i]) {
                if ((m[i] & 0xc0) == 0xc0 && i + 1 <= length) {
                    code_count[m[i] & 0x1f]++;
                    alias += (m[i] & 0x20) != 0;
                    last = i;
                    i += 2;
                } else {
                    i++;
                }
            }
            ends_code1 += last == length - 1 && (m[last] & 0x1f) == 1 && m[length] == 0 && i == length + 1;
            /* to draw: an English message of two lines or more with at
             * least 20 different glyphs (some files hold placeholders) */
            if (pick_lang < 0 && lang == KIT_US && whole.units >= 40 && whole.lines >= 2) {
                unsigned char seen[256] = {0};
                int distinct = 0;
                for (int i = 0; i < length && m[i]; i++) {
                    if ((m[i] & 0xc0) == 0xc0) {
                        i++;
                        continue;
                    }
                    distinct += !seen[m[i]];
                    seen[m[i]] = 1;
                }
                if (distinct >= 20)
                    pick_lang = lang, pick_file = file, pick_index = a;
            }
        }
    }
    fclose(f);

    printf("control codes used:");
    for (int k = 0; k < 32; k++)
        if (code_count[k])
            printf(" %d (%d)", k, code_count[k]);
    printf("; alias bytes %d; messages ending with code 1, argument 0: %d of %d\n", alias, ends_code1, layouts);
    CHECK(ends_code1 == layouts, "every message ends with code 1, argument 0");

    /* the oracle enumerated what the kit enumerates */
    for (int lang = 0; lang < KIT_LANGUAGES; lang++) {
        int files = kit_event_file_count(lang), messages = 0, empty = 0;
        for (int i = 0; i < files; i++) {
            int n = kit_event_message_count(lang, i);
            messages += n > 0 ? n : 0;
            empty += n == 0;
            CHECK(n >= 0, "language %d file %d reads", lang, i);
        }
        CHECK(ofiles[lang] > 0 && files == ofiles[lang], "language %d files: kit %d, tool %d", lang, files, ofiles[lang]);
        CHECK(omessages[lang] > 0 && messages == omessages[lang], "language %d messages: kit %d, tool %d", lang,
              messages, omessages[lang]);
        printf("language %d: %d files (%d without messages), %d messages\n", lang, files, empty, messages);
    }

    /* bytes stay where they were across languages and a second read */
    int first = -1;
    for (int i = 0; i < kit_event_file_count(KIT_US) && first < 0; i++)
        if (kit_event_message_count(KIT_US, i) > 0)
            first = i;
    const unsigned char *p0 = kit_event_message(KIT_US, first, 0, &length);
    int len0 = length;
    unsigned int crc0 = p0 ? (unsigned int)crc32(0, p0, (unsigned int)len0 + 1) : 0;
    for (int lang = 0; lang < KIT_LANGUAGES; lang++)
        (void)kit_event_message(lang, first, 0, NULL);
    kit_set_language(KIT_FR);
    CHECK(p0 && kit_event_message(KIT_US, first, 0, &length) == p0 && length == len0 &&
              (unsigned int)crc32(0, p0, (unsigned int)len0 + 1) == crc0,
          "a message keeps its bytes across languages");
    kit_set_language(KIT_US);

    /* bad indices */
    int files = kit_event_file_count(KIT_US), n0 = kit_event_message_count(KIT_US, first);
    CHECK(kit_event_file_count(-1) == -1 && kit_event_file_count(KIT_LANGUAGES) == -1, "bad language");
    CHECK(kit_event_message_count(-1, first) == -1 && kit_event_message_count(KIT_LANGUAGES, first) == -1,
          "message count of a bad language");
    CHECK(kit_event_message_count(KIT_US, -1) == -1 && kit_event_message_count(KIT_US, files) == -1, "bad file");
    length = 7;
    CHECK(kit_event_message(KIT_US, first, -1, &length) == NULL && length == 0, "message -1");
    length = 7;
    CHECK(kit_event_message(KIT_US, first, n0, &length) == NULL && length == 0, "message past the count");
    CHECK(kit_event_message(KIT_US, files, 0, &length) == NULL && kit_event_message(KIT_US, -1, 0, &length) == NULL,
          "message of a bad file");
    CHECK(kit_event_message(-1, first, 0, &length) == NULL && kit_event_message(4, first, 0, &length) == NULL,
          "message of a bad language");
    CHECK(kit_event_message(KIT_US, first, 0, NULL) == p0, "LENGTH may be NULL");
    for (int i = 0; i < files; i++)
        if (kit_event_message_count(KIT_US, i) == 0)
            CHECK(kit_event_message(KIT_US, i, 0, &length) == NULL && length == 0, "file %d has no message 0", i);
    CHECK(kit_event_table_count(NULL, 10) == -1 && kit_event_table_message(NULL, 10, 0, &length) == NULL,
          "NULL table");

    /* truncated copies of a table: the count is the whole one or -1, and
     * a message is its bytes or NULL */
    unsigned int size = 0;
    unsigned char *table = romfs_pak_entry("event/rom/ev_msg0_rom.idx", "event/rom/ev_msg0.pak", first, &size);
    CHECK(table && kit_event_table_count(table, size) == n0, "the table read whole");
    int was_whole = 0, regressed = 0, wrong = 0;
    for (unsigned int n = 0; table && n <= size; n++) {
        unsigned char *c = copy(table, n);
        int k = kit_event_table_count(c, n);
        if (k != -1 && k != n0)
            wrong++;
        if (k == n0)
            was_whole = 1;
        else if (was_whole)
            regressed++;
        for (int i = 0; i < n0; i++) {
            int l = -1;
            const unsigned char *m = kit_event_table_message(c, n, i, &l);
            const unsigned char *w = kit_event_table_message(table, size, i, NULL);
            if (m ? !w || memcmp(m, w, (size_t)l + 1) != 0 || m - c != w - table : l != 0)
                wrong++;
        }
        free(c);
    }
    CHECK(wrong == 0 && regressed == 0 && was_whole, "truncated tables: %d wrong, %d regressed", wrong, regressed);
    if (table && size > 12) {
        unsigned char *c = copy(table, size);
        c[2] = c[3] = c[4] = c[5] = 0;   /* record 0's length 0 */
        CHECK(kit_event_table_count(c, size) == -1 && kit_event_table_message(c, size, 0, &length) == NULL,
              "a record of length 0");
        memcpy(c, table, size);
        c[6] = c[7] = c[8] = 0xff, c[9] = 0x7f;   /* record 0's text far past the table */
        CHECK(kit_event_table_count(c, size) == -1 && kit_event_table_message(c, size, 0, &length) == NULL,
              "a text past the table");
        memcpy(c, table, size);
        c[0] = 0xff, c[1] = 0xff;   /* a count past the records */
        CHECK(kit_event_table_count(c, size) == -1, "a count past the records");
        free(c);
    }
    free(table);

    /* one message drawn */
    CHECK(pick_lang >= 0, "a message to draw");
    if (pick_lang >= 0) {
        const unsigned char *m = kit_event_message(pick_lang, pick_file, pick_index, &length);
        unsigned int back = UI_RGBA(24, 28, 48, 255);
        canvas_clear(&canvas, back);
        KitTextStyle s = kit_text_style(KIT_INK_MESSAGE, KIT_LEFT);
        s.valign = KIT_TOP;
        UiRect r = {16, 16, 608, 328};
        KitTextInfo info = kit_text_draw(&canvas, KIT_ALL, r, m, length + 1, &s);
        int inked = 0, outside = 0;
        for (int y = 0; y < UI_H; y++)
            for (int x = 0; x < UI_W; x++)
                if (canvas.px[y][x] != back) {
                    inked++;
                    outside += !kit_hit(r, x, y);
                }
        printf("drawn: language %d file %d message %d, %d lines, %d units, %d pages\n", pick_lang, pick_file,
               pick_index, info.lines, info.units, info.pages);
        CHECK(info.units > 0 && inked > 0 && outside == 0, "the message draws inside its rect (%d inked, %d outside)",
              inked, outside);
        char path[1024];
        snprintf(path, sizeof path, "%s/event_text.png", argv[2]);
        CHECK(kit_canvas_write_png(&canvas, (UiRect){0, 0, UI_W, 16 + info.h + 16 > UI_H ? UI_H : 16 + info.h + 16}, path) == 0,
              "write %s", path);
    }

    /* another open reads the new image; old bytes stay readable */
    if (kit_open(argv[1]) == 0) {
        const unsigned char *p1 = kit_event_message(KIT_US, first, 0, &length);
        CHECK(p1 && length == len0 && (unsigned int)crc32(0, p1, (unsigned int)len0 + 1) == crc0 &&
                  (unsigned int)crc32(0, p0, (unsigned int)len0 + 1) == crc0,
              "after a second open");
    }

    printf("layouts compared: %d\n", layouts);
    printf("kit_event_text_test: %d checks, %d failures\n", checks, failures);
    return failures != 0;
}
