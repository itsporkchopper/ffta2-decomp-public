/* The game's font from the ROM (docs/formats/font.md): 16x16 2bpp glyph
 * cells, per-glyph widths and the BGR555 font colours, drawn onto the UI
 * canvas. Encoded text is the game's byte string (docs/formats/text.md):
 * byte 0 ends it, a byte with (b & 0xc0) == 0xc0 starts a two-byte control
 * code (code b & 0x1f, then its argument), any other byte is a glyph.
 *
 * Layout of a run (font_measure and font_draw agree on it):
 *  - a glyph draws its cell at the pen and moves the pen by its width;
 *  - control codes 0, 1 and 8 end the line; font_draw continues 16 pixels
 *    lower (the window's row pitch, Obj_BuildWindowTextPage.c:291);
 *  - codes 12, 13 and 15 move the pen by -arg, +arg and 6-if-arg-is-0
 *    (EventMessage_GetTokenAdvance, MsgGroupEventMessageRuntime.c:494-504);
 *  - code 10 (substitution) needs game state and is 0 wide; code 11
 *    (inline graphic, a button icon) is as wide as font_set_inline_graphic's
 *    hook says and drawn by it (0 wide with no hook); every other code is
 *    skipped;
 *  - byte 0, the end of LENGTH, or a control byte whose argument lies past
 *    LENGTH ends the run.
 * The advance is EventMessage_MeasureMaxLineWidth's
 * (MsgGroupEventMessageRuntime.c:272-315): the widest line, a line ended
 * by code 8 counting 12 more; unlike the game it is not cut to 8 bits. */
#ifndef PORT_UI_FONT_H
#define PORT_UI_FONT_H

#include "canvas.h"

/* Load menu/font/UseMoji_image.bin, FontWidthTable.bin and fontpalette.bin
 * through romfs_read (romfs_open first). 0 on success, -1 when a file is
 * missing or malformed (the font is then unloaded). */
int font_load(void);

/* Advance in pixels of glyph byte GLYPH (FontWidthTable.bin at the glyph
 * record's width index + 2); 0 for byte 0, bytes past the glyph count, or
 * when no font is loaded. */
int font_glyph_width(unsigned int glyph);

/* The advance of LENGTH bytes of ENCODED (see above). */
int font_measure(const unsigned char *encoded, int length);

/* Draw LENGTH bytes of ENCODED with the pen's top-left at X, Y. Nothing
 * outside CLIP (or the canvas) is written; glyph value 0 is transparent.
 * PALETTE picks four colours of fontpalette.bin: glyph value v (1-3) takes
 * colour 4 * PALETTE + v of the file's colour list, as
 * Graphics_ConvertIndexedPixelData maps v to v + 4 * palette
 * (Graphics_ConvertIndexedPixelData.c:35-38). The file holds n 16-colour
 * palettes, so PALETTE runs 0 .. 4n - 1 (4k + j is block j of 16-colour
 * palette k); out of range draws nothing. Returns font_measure's advance. */
int font_draw(Canvas *canvas, UiRect clip, int x, int y, const unsigned char *encoded, int length, int palette);

/* Four-colour blocks in fontpalette.bin (font_draw's PALETTE range). */
int font_palette_count(void);
/* Block PALETTE's colours for glyph values 1-3 (RGBA[0] is 0), as
 * font_draw uses them. 0 on success; -1 (all 0) out of range. */
int font_palette_colors(int palette, unsigned int rgba[4]);
/* font_draw with the caller's opaque colours for glyph values 1-3; a value
 * whose colour has alpha 0 is not drawn (an outline-only or fill-only
 * pass). */
int font_draw_colors(Canvas *canvas, UiRect clip, int x, int y, const unsigned char *encoded, int length,
                     const unsigned int rgba[4]);

/* Inline graphic ID (control code 11's argument): returns its advance and,
 * when CANVAS is set, draws it with its top-left at X, Y inside CLIP. */
typedef int (*FontInlineGraphic)(Canvas *canvas, UiRect clip, int x, int y, unsigned int id);
void font_set_inline_graphic(FontInlineGraphic hook);
FontInlineGraphic font_inline_graphic(void);

#endif
