/* The game's English message tables (docs/formats/text.md) and an encoder
 * for port-only strings. */
#ifndef PORT_UI_TEXT_H
#define PORT_UI_TEXT_H

/* Message ID of message table TABLE: TABLE is the entry (message group) of
 * system/rom/JD_message_0.pak that Msg_LoadGroup opens
 * (src/main/MsgGroupEventMessageRuntime.c:208-212; language 0 = us,
 * Language_GetResourceCode.c:12-23), ID the record in it. The game's
 * message id M is TABLE = M / 1000, ID = M % 1000 (Msg_GetString,
 * MsgGroupEventMessageRuntime.c:427-437). Ids 1 and 0x32e8, which
 * Msg_GetString answers with substitutions (:409-426), are plain records
 * here.
 *
 * Returns the encoded bytes and sets *LENGTH to the record's byte length
 * less one, as Msg_GetEncodedByteLength returns
 * (MsgGroupEventMessageRuntime.c:453-477).
 * The record's last byte (the 0 terminator, or the argument of the closing
 * code 1) is at index *LENGTH and readable. NULL for a missing group,
 * ID past the table's count, or a record outside the table. The tables
 * are read through romfs on first use and kept for the life of the
 * process: the pointer stays valid; it is not reloaded by a later
 * romfs_open. */
const unsigned char *text_message(int table, int id, int *length);

/* The language text_message reads: Language_GetResourceIndex 0 (English,
 * the default) to 3, the N of JD_message_N.pak
 * (MsgGroupEventMessageRuntime.c:120, :211). Pointers already returned
 * stay valid. -1 for another index. */
int text_set_language(int index);

/* Encode ASCII for the font: letters, digits and the symbols the game's
 * own encoder knows (TextEncodingAndInlineGraphics.c:96-118), then any
 * other character found in the ROM's character list
 * (menu/font/UseMoji_table.bin, character i = glyph i + 1, font.md), else
 * glyph 0x74 '?' as the game does (:118). '\n' becomes control code 0.
 * Writes at most CAPACITY bytes, no terminator. Returns the encoded
 * length, or -1 when it does not fit in CAPACITY. */
int text_encode_ascii(const char *ascii, unsigned char *out, int capacity);

#endif
