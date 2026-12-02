/* The UI kit: the game's own UI art, font, text, layouts and motion as
 * primitives for composing new screens (docs/native/kit.md).
 *
 * Standalone: the kit needs a ROM image and nothing else. No running game,
 * no game memory, no port/runtime. It builds on the pure files of port/ui
 * (romfs, canvas, font, text, art, dsl, glyphs, motion) and draws on the
 * same 640x360 Canvas, so a one-screen view can use every primitive. */
#ifndef PORT_KIT_H
#define PORT_KIT_H

#include "kit_draw.h"

/* Open the ROM image at PATH (read whole, kept for the life of the
 * process) and load the font. 0 on success; -1 with a line on stderr. */
int kit_open(const char *path);
/* The same over an image already in memory (card_rom() in the port). The
 * image must stay valid. */
int kit_open_memory(const unsigned char *rom, unsigned int size);
int kit_ready(void);
/* Counts the opens (kit_open, kit_open_memory, failed ones too): a module
 * that keeps pointers into the image reloads when it changes. */
unsigned int kit_open_count(void);

/* SIZE bytes of the main program's static data at DS address ADDRESS, read
 * from the ROM's ARM9 image (stored uncompressed: header 0x20 offset, 0x28
 * load address, 0x2c size), or NULL when the range is not inside it. This
 * is how the kit reads the tables the game keeps in code (inline graphic
 * rects, texture name lists) without a running game. */
const unsigned char *kit_static(unsigned int address, unsigned int size);
/* A NUL-terminated string there (at most 63 characters), or NULL. */
const char *kit_static_string(unsigned int address);

/* The language of everything the kit loads by language: localized UI
 * textures, layouts, messages. Language_GetResourceIndex's 0 "us" (the
 * default), 1 "de", 2 "es", 3 "fr". Images, layouts and message bytes
 * already handed out stay valid. -1 for another index. (kit_nc.h and
 * kit_assets.h take their language themselves.) */
enum { KIT_US, KIT_DE, KIT_ES, KIT_FR, KIT_LANGUAGES };
int kit_set_language(int language);
int kit_language(void);

/* The game's UI colour table, menu/dst_bin/menu_color.bin (UiColor_Get.c:5-6):
 * entry INDEX as an opaque colour, black past the table as the game
 * returns 0. DSL images and scrollbars name their colours by these
 * indices. */
int kit_color_count(void);
unsigned int kit_color(int index);
/* The entry as stored (BGR555). */
unsigned int kit_color555(int index);
/* COLOR (premultiplied) as a straight tint for KitPaint. */
unsigned int kit_as_tint(unsigned int color);

#endif
