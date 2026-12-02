/* Event message text: the narration and dialogue of event scripts,
 * event/rom/ev_msg%d.pak through event/rom/ev_msg%d_rom.idx, %d the
 * language (gEventMessageIndexInitPathFmt, gEventMessagePakPathFmt with
 * Language_GetResourceIndex(); EventScriptArchiveResources.c:49-50,
 * :111-112; docs/formats/eventscript.md:22, text.md, archive.md:159).
 * tools/ffta2text.py (parse_table) is the reference and the test oracle.
 *
 * A file is a pak entry; the event that loads scene entry N loads entry N
 * here and points its message table at it when the entry has bytes
 * (EventScriptArchiveResources.c:111-125). The table is the JD_message
 * layout (text.md "Table layout"): u16 count at 0; record i at 2 + 10 i:
 * u32 byte length (terminator included), u32 offset from the table, u8
 * segment count, u8 unread. EventMessage_ReadRecord
 * (MsgGroupEventMessageRuntime.c:388-400) reads record i with no check of
 * the count or the offsets; the kit checks both.
 *
 * A message is returned as port/ui/text.h text_message returns a
 * JD_message record: the encoded bytes (text.md "Encoding": glyph bytes,
 * two-byte control codes (b & 0xc0) == 0xc0, 0 ends the string) and
 * *LENGTH = the record's byte length less one (Msg_GetEncodedByteLength,
 * MsgGroupEventMessageRuntime.c:476-477), the record's last byte readable
 * at [*LENGTH]. Draw it as kit_text_message does (kit_text.c:328-334):
 * kit_text_draw (or kit_text_measure) over *LENGTH + 1 bytes.
 *
 * In the ROM every ev_msg message ends with code 1 and argument 0, and the
 * codes used are 0, 1, 2, 3, 6, 7, 8, 10, 11 and 14 (all four languages).
 * What kit_text.h does with them: 0 and 8 end a line (8 adds 12 pixels);
 * 1 ends a page (KitTextStyle.page picks the page drawn); 11 draws its
 * inline graphic; 10 draws the substitution the style's hook returns and
 * nothing without one (the game's Text_ResolveSubstitution reads game
 * state); 2, 3, 6, 7 and 14 (input waits, pause, choice block start,
 * sound) take no space and nothing acts on them.
 *
 * Bytes are read once and kept: pointers stay valid for the life of the
 * process, across language changes and another kit_open (which makes
 * later calls read the new ROM). */
#ifndef PORT_KIT_EVENT_TEXT_H
#define PORT_KIT_EVENT_TEXT_H

/* LANG is kit.h's KIT_US .. KIT_FR (Language_GetResourceIndex 0-3), as
 * kit_language() gives it; another value fails. */

/* Entries of ev_msg%d_rom.idx (records after the scratch word less one:
 * entry c needs records c and c + 1, FileEntry.c:467-468), or -1. */
int kit_event_file_count(int lang);
/* Messages in file FILE: the table's count. 0 for an entry with no bytes
 * (FileEntry_GetSize 0: the game leaves the event without messages,
 * EventScriptArchiveResources.c:113-124) and for a type 5-7 entry. For
 * those the game's size is (next.sizeLowBits + sizeHighBits) << 7
 * (FileEntry.c:483), about 8 MB for each of the 72 type-7 entries of each
 * language, so it allocates that, reads into scratch only and leaves the
 * buffer unwritten (FileEntry.c:217-221, :231-234; archive.md:175-178);
 * what an event would show from it is not established, and the kit (as
 * ffta2text) gives no messages. -1 for a bad LANG or FILE, an entry that
 * does not read, or records or texts past the entry. */
int kit_event_message_count(int lang, int file);
/* Message INDEX of FILE as above, or NULL (and *LENGTH 0). LENGTH may be
 * NULL. */
const unsigned char *kit_event_message(int lang, int file, int index, int *length);

/* The same over a table the caller holds (a copy, a truncated or edited
 * entry), for tests and tools. kit_event_table_count checks every record
 * and its text against SIZE, as kit_event_message_count does. */
int kit_event_table_count(const unsigned char *table, unsigned int size);
const unsigned char *kit_event_table_message(const unsigned char *table, unsigned int size, int index,
                                             int *length);

/* ---- quest briefings, rumours and notices
 * system/rom/JH_questtext_%d.pak, JH_uwasatext_%d.pak and
 * JH_freepapermes_%d.pak (indexed by JH_*_rom_%d.idx): one entry per
 * quest, rumour or notice, a message table of the same layout two bytes
 * into the entry (UiWindowResourceLoadRuntime.c:744-790,
 * ov007/MenuWidget_GetCompositeStringTable.c:5; docs/formats/text.md). The
 * text is the same encoding as above. Nothing is cached: the message is
 * copied into the caller's buffer. */
typedef enum {
    KIT_BOOK_QUEST,     /* JH_questtext: entry = quest */
    KIT_BOOK_RUMOR,     /* JH_uwasatext */
    KIT_BOOK_NOTICE,    /* JH_freepapermes */
    KIT_BOOK_COUNT,
} KitBook;

/* Entries of BOOK in LANG, or -1. */
int kit_book_entry_count(KitBook book, int lang);
/* Messages in ENTRY's table: 0 for an entry with no bytes, -1 for a bad
 * argument or a table that does not hold together. */
int kit_book_message_count(KitBook book, int lang, int entry);
/* Message INDEX of ENTRY copied to OUT (at most OUT_SIZE bytes, its
 * closing code included). Returns the length as kit_event_message gives
 * it (draw with length + 1), or -1, also when OUT is too small. */
int kit_book_message(KitBook book, int lang, int entry, int index, unsigned char *out, int out_size);

#endif
