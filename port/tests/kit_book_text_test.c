/* Quest, rumour and notice text (kit_event_text.h, kit_book_*) against
 * the oracle file kit_book_text_test.sh makes with tools/ffta2text.py.
 * kit_book_text_test ROM ORACLE.tsv */
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>

#include "kit.h"
#include "kit_event_text.h"
#include "kit_text.h"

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

int main(int argc, char **argv)
{
    if (argc < 3 || kit_open(argv[1]) != 0) {
        printf("usage: kit_book_text_test ROM ORACLE.tsv\n");
        return 2;
    }
    FILE *f = fopen(argv[2], "r");
    if (!f) {
        printf("cannot read %s\n", argv[2]);
        return 2;
    }
    static unsigned char out[4096];
    char line[256];
    int books = 0, entries = 0, messages = 0, with_text = 0;
    while (fgets(line, sizeof line, f)) {
        int book, lang, a, b, c, d;
        unsigned int crc;
        if (sscanf(line, "N %d %d %d", &book, &lang, &a) == 3) {
            books++;
            CHECK(kit_book_entry_count((KitBook)book, lang) == a, "book %d lang %d: %d entries, the tool says %d", book, lang,
                  kit_book_entry_count((KitBook)book, lang), a);
            CHECK(kit_book_message_count((KitBook)book, lang, a) == -1 && kit_book_message_count((KitBook)book, lang, -1) == -1 &&
                  kit_book_message((KitBook)book, lang, a, 0, out, sizeof out) == -1, "book %d lang %d: entries past the end fail", book, lang);
        } else if (sscanf(line, "E %d %d %d %d %d %d", &book, &lang, &a, &b, &c, &d) == 6) {
            entries++;
            int count = kit_book_message_count((KitBook)book, lang, a);
            /* type 0 with bytes: the tool's count; no bytes: none */
            if (b == 0 && c >= 4)
                CHECK(count == d, "book %d lang %d entry %d: %d messages, the tool says %d", book, lang, a, count, d);
            else
                CHECK(count <= 0, "book %d lang %d entry %d (type %d, %d bytes): %d messages", book, lang, a, b, c, count);
            CHECK(kit_book_message((KitBook)book, lang, a, d > 0 ? d : 0, out, sizeof out) == -1 &&
                  kit_book_message((KitBook)book, lang, a, -1, out, sizeof out) == -1, "book %d entry %d: messages past the end fail", book, a);
        } else if (sscanf(line, "M %d %d %d %d %d %u", &book, &lang, &a, &b, &c, &crc) == 6) {
            messages++;
            int length = kit_book_message((KitBook)book, lang, a, b, out, sizeof out);
            /* the tool's length counts the closing code, the kit's does not */
            CHECK(length == c - 1, "book %d lang %d entry %d message %d: length %d, the tool says %d", book, lang, a, b, length, c - 1);
            if (length >= 0) {
                CHECK((unsigned int)crc32(0, out, (unsigned int)c) == crc, "book %d lang %d entry %d message %d: bytes differ", book, lang, a, b);
                /* too small a buffer is refused; one that just fits is not */
                CHECK(kit_book_message((KitBook)book, lang, a, b, out, length) == -1 &&
                      kit_book_message((KitBook)book, lang, a, b, out, length + 1) == length, "entry %d message %d: buffer bounds", a, b);
                /* and the kit's text calls take it */
                if (messages % 97 == 0 && length > 0) {
                    KitTextStyle st = kit_text_style(0, KIT_LEFT);
                    KitTextInfo info = kit_text_measure(out, length + 1, 240, &st);
                    with_text += info.pages > 0;
                }
            }
        }
    }
    fclose(f);
    CHECK(books == 12 && entries > 100 && messages > 100, "the oracle covered %d books, %d entries, %d messages", books, entries, messages);
    CHECK(with_text > 0, "the kit's text calls measure these messages (%d did)", with_text);
    CHECK(kit_book_entry_count((KitBook)-1, 0) == -1 && kit_book_entry_count(KIT_BOOK_COUNT, 0) == -1 && kit_book_entry_count(KIT_BOOK_QUEST, 4) == -1 &&
          kit_book_entry_count(KIT_BOOK_QUEST, -1) == -1 && kit_book_entry_count((KitBook)INT_MAX, INT_MIN) == -1, "bad books and languages fail");
    CHECK(kit_book_message(KIT_BOOK_QUEST, 0, 0, 0, NULL, 100) == -1 && kit_book_message(KIT_BOOK_QUEST, 0, 0, 0, out, 0) == -1 &&
          kit_book_message(KIT_BOOK_QUEST, 0, INT_MAX, INT_MAX, out, INT_MIN) == -1, "bad buffers fail");
    printf("kit_book_text_test: %d checks, %d failures (%d entries, %d messages)\n", checks, failures, entries, messages);
    return failures != 0;
}
