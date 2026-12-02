/* A UI described as text: one primitive per line, drawn top to bottom.
 * The way to compose a screen from the kit without writing C, and the
 * format kit_compose (tools/native/kit_build.sh) renders to a PNG.
 *
 *   # comment
 *   origin X Y                      following coordinates are relative to X, Y
 *   anchor W H AT [DX DY]           origin = a W x H box at AT of the canvas
 *   ds AT [DX DY]                   origin = a DS screen (256 x 192) at AT
 *        AT: topleft top topright left center right bottomleft bottom
 *            bottomright (kit_screen.h)
 *   backdrop X Y W H TEXTURE [mode=center|cover|contain|stretch|tile|
 *            extend|mirror] [at=AT] [palette=N]     art filling a 16:9 area
 *   softextend X Y W H [around]     the canvas outside X Y W H filled from
 *                                   what is drawn there, its edge averaged
 *                                   and darkened outward (kit_extend_soft;
 *                                   around: above and below too)
 *   clip X Y W H | clip off
 *   fill X Y W H #rrggbb[aa]
 *   gradient X Y W H #from #to [horizontal] [smooth]
 *   outline X Y W H #rrggbb[aa] [t=N]
 *   line X0 Y0 X1 Y1 #rrggbb[aa]
 *   dim X Y W H [alpha=N]           black at N of 31 (default 16)
 *   brightness X Y W H LEVEL        -16..16
 *   frame X Y W H [style=framed|full|list|plain|mirror] [palette=N]
 *         [color=#rrggbb] [alpha=N] [scale=N] [title=N] [title2=N]
 *   message X Y W [right] [palette=N]              the event window's frame
 *   messagebox X Y W H "markup" [placement=0..3] [face=N] [flip] [more]
 *         [reveal=N] [width=N]
 *   dialogue X Y W H "markup" [face=N] [right] [flip] [more] [reveal=N]
 *         [page=N] [width=N] [ink=N]   a box in the area's bottom with the
 *                                   face beside it (kit_dialogue)
 *   textbox X Y W H "markup" [style=..] [center] [modal] [title=N] [ink=N]
 *   text X Y W H "markup" [ink=N] [align=left|center|right]
 *        [valign=top|middle|bottom] [wrap] [shadow] [alpha=N] [reveal=N]
 *        [color=#rrggbb]            the glyph face's colour
 *   messagebox, dialogue, textbox and text take game text in place of
 *        "markup", in the kit's language (kit_language; kit_event_text.h):
 *        event=FILE:INDEX           event message INDEX of ev_msg entry FILE
 *                                   (kit_event_message)
 *        book=quest|rumor|notice:ENTRY:INDEX   message INDEX of a quest
 *                                   briefing, rumour or notice (kit_book_message)
 *        The command's flags follow as usual. A line with both, or with
 *        "markup" as well, fails. (say has no such option:
 *        kit_text_fitted takes markup only.)
 *   piece X Y TEXTURE RECT  [palette=N] [flip=x|y|xy] [alpha=N]
 *          [tint=#rrggbb] [w=N] [h=N]
 *   slice X Y W H TEXTURE RECT LEFT RIGHT [vertical] [palette=N]
 *   image X Y KIND ARG.. [w=N h=N] [mode=..] [at=AT] [flip=..] [alpha=N]
 *         [tint=#rrggbb]            any picture the kit loads, at its own
 *                                   size or filling W x H by MODE (backdrop's):
 *         texture NAME [BANK]       a whole UI texture
 *         scene N [screen]          a sub-screen scene (kit_nc_scene), 256 x 256;
 *                                   "screen" keeps the 256 x 192 the DS shows
 *         ncsprite ENTRY LIST       a sub-screen sprite list (kit_nc_sprite)
 *         job N                     a job label
 *         tex PATH                  a .tex file (kit_memtex)
 *         area N [REVEALED]         a world map area picture
 *         node N                    a world map node graphic
 *         cel PATH INDEX            a frame of a cel file (kit_cel)
 *         frame SET FRAME [PALETTE] a unit sprite frame
 *         glyph N [INK]             a font glyph
 *         maptex REC TEX [VARIANT]  battle map record REC's texture TEX in
 *                                   palette variant VARIANT (kit_map_texture)
 *         efxtex FILE TEX           an effect file's texture (kit_efx_texture_image)
 *         efxsprite FILE SPRITE FRAME   a sprite's logical frame FRAME: the
 *                                   picture of its first record
 *                                   (kit_efx_sprite_frame, kit_efx_sprite_image)
 *         efxoam FILE SPRITE FRAME  an OAM sprite's frame with the colours its
 *                                   element pairs with it (kit_efx_oam_image,
 *                                   colour -1), its box's top-left at X, Y
 *         efxbg FILE INDEX          a BG3 screen (kit_efx_bg3_image)
 *              FILE: an index (0 .. kit_efx_count() - 1) or a game path such
 *              as "effect/common/c_all_title.efx" (kit_efx_find). TEX,
 *              SPRITE and INDEX count the file's payloads of that kind in
 *              file order (kit_efx_info), not their key numbers. These are
 *              decoded once and kept (kit_scene_cache_info below)
 *   sprite X Y SET ANIM [palette=N] [direction=0..3] [once] [tick=N]
 *                                   a unit sprite, animated by the tick
 *   display X Y NAME|INDEX [tick=N] [variant=N] [number=N]
 *                                   a display instance (banner, indicator),
 *                                   whole, its origin at X, Y
 *   display X Y NAME|INDEX fit=none|contain|cover|stretch|integer [w=N h=N]
 *           [at=AT] ...             the same as the game shows it, on a DS
 *                                   screen fitted into X Y W H (kit_view.h;
 *                                   W, H default to the rest of the canvas):
 *                                   fit=cover runs a banner edge to edge
 *   face X Y W H ID [flip] [center]
 *   item X Y ID | itemrow X Y W H ID [ink=N]
 *   unit X Y ENTRY | status X Y INDEX | button X Y NAME [device=..]
 *   number X Y FAMILY VALUE [digits=N] [zero] [align=..] [palette=N]
 *          FAMILY: large medium small party battle save
 *   gauge X Y W H VALUE MAX #fill #track
 *   gaugeart X Y W PERCENT | forecast X Y PERCENT | vgauge X Y PERCENT
 *   scrollbar X Y H VISIBLE TOTAL POSITION [track=N] [thumb=N]
 *   cursor X Y [grid] | indicator X Y [selected] [disabled]
 *   arrow X Y [down] | pagearrow X Y [left] | more X Y
 *   list X Y W H [style=..] [selected=N] [first=N] [visible=N] [header=N]
 *        [modal] [noscroll] [themed]   themed: frame from the theme
 *     row "label" ["value"] [disabled] [icon=N]     (following lines)
 *   tabs X Y W H SELECTED "a" "b" ...
 *   label X Y W H "label" "value" [ink=N] [valueink=N]
 *   strip X Y W H ["title"] [message=N] [gil=N] [ink=N] [valueink=N]
 *                                   the status strip (kit_status_strip):
 *                                   the title, the money with "Gil"
 *   hints X Y W H [device=keyboard|ds|nintendo|xbox|playstation] [left]
 *     hint NAME "label"                             (following lines)
 *   theme game|field|dusk|glass|paper              the look the next four
 *                                   take (kit_theme.h), for this scene
 *   ground X Y W H                  the theme's backdrop
 *   window X Y W H ["heading"] [modal]             a themed window
 *   say X Y W H "markup" [role=body|selected|value|title|muted]
 *       [fit=ellipsis|marquee|clip] [align=..] [ink=N]
 *                                   one themed line that always fits its
 *                                   box (kit_textfit.h)
 *   bar X Y W H VALUE MAX           a gauge in the theme's colours
 *   shadow X Y W H [blur=N] [dx=N] [dy=N] [alpha=N]   a soft shadow under
 *                                   a box: draw it before the window
 *   blur X Y W H [radius=N] [passes=N]             effects on what is
 *   mosaic X Y W H SIZE                            already drawn there
 *   desaturate X Y W H [amount=N]                  (kit_fx.h; amounts
 *   tint X Y W H #rrggbb [amount=N]                 are of 256)
 *   vignette X Y W H [inner=N] [strength=N]
 *   scanlines X Y W H [strength=N]
 *   actor X Y SET ANIM [palette=N] [direction=N] [once] [tick=N]
 *       [scale=N | sx=N sy=N] [lift=N] [shadow=N] [outline=#rrggbb]
 *       [flash=N] [flashcolor=#rrggbb] [gray=N] [dissolve=N] [alpha=N]
 *       [trail=N tdx=N tdy=N tticks=N]
 *                                   a unit sprite dressed (kit_actor.h):
 *                                   scales and flash are of 256
 *   glow X Y RADIUS #rrggbb [strength=N]           light, added to what
 *   ring X Y RADIUS #rrggbb [thickness=N] [strength=N]   is there
 *   shockwave X Y RADIUS #rrggbb [tick=N] [duration=N]   (kit_vfx.h)
 *   rays X Y RADIUS #rrggbb [count=N] [period=N] [strength=N]
 *   slash X Y RADIUS #rrggbb [from=N] [sweep=N] [tick=N] [duration=N]
 *                                   a blade's arc; angles 1024 to a turn
 *   bolt X0 Y0 X1 Y1 #rrggbb [seed=N] [strength=N]       lightning
 *   bloom X Y W H [threshold=N] [radius=N] [strength=N]  bright parts glow
 *   zoom X Y W H SCALE [cx=N] [cy=N]               the camera: magnify what
 *                                   is drawn (SCALE of 256, 256-2048)
 *   aberration X Y W H AMOUNT       red and blue pulled AMOUNT px apart
 *   speedlines X Y W H #rrggbb [cx=N] [cy=N] [inner=N] [count=N] [strength=N]
 *   particles X Y W H sparkle|embers|motes|rain|snow|confetti|heal|burst|dust
 *       [count=N] [seed=N] [life=N] [speed=N] [size=N] [color=#..]
 *       [color2=#..] [tick=N] [add|paint]          burst and dust play
 *                                   once from tick 0; the rest loop
 *   popup X Y NUMBER|"markup" [kind=damage|heal|critical|miss] [tick=N]
 *       [ink=N]                     a pop-up number or word, tick 0 on
 *   layout FILE ID X Y [origin] [opacity=N] [waves]
 *          [fit=.. w=N h=N at=AT]   fit: on a DS screen fitted into X Y W H
 *     set ID show=0|1 text="markup" number=N rect=N palette=N percent=N
 *            opacity=N dim=0|1 x=N y=N w=N h=N items=N select=N
 *
 * The canvas is 640 x 360 (16:9); coordinates may be anywhere on it.
 * Button NAMEs: A B X Y L R LEFT DOWN UP RIGHT START SELECT. Numbers are
 * decimal or 0x hex. TICK animates what animates (cursors, waves, the
 * more marker). */
#ifndef PORT_KIT_SCENE_H
#define PORT_KIT_SCENE_H

#include "kit_draw.h"

/* Draw SOURCE on C inside CLIP. Returns the number of lines that failed
 * (unknown command, bad arguments, an asset that does not load); the
 * first failure's message goes to ERROR when given. */
int kit_scene_draw(Canvas *c, UiRect clip, const char *source, unsigned int tick, char *error, int error_size);
/* The same from a file; -1 when it cannot be read. */
int kit_scene_draw_file(Canvas *c, UiRect clip, const char *path, unsigned int tick, char *error, int error_size);

/* The decoded pictures image maptex / efxtex / efxsprite / efxoam / efxbg
 * keep, for the life of the process: at most KIT_SCENE_CACHE_PICTURES of
 * them and KIT_SCENE_CACHE_BYTES of pixels (one larger picture alone may
 * pass that), the least recently drawn freed first; all freed when another
 * ROM is opened (kit_open_count). What it holds now and how many decodes
 * it has made, for tests. Any argument may be NULL. */
enum { KIT_SCENE_CACHE_PICTURES = 32, KIT_SCENE_CACHE_BYTES = 8 << 20 };
void kit_scene_cache_info(int *pictures, long *bytes, unsigned long *decodes);

#endif
