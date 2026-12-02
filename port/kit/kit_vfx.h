/* Visual effects drawn on top of a composition: light (glow, rays,
 * shockwave rings), particles (sparkles, dust, bursts, embers, rain,
 * snow, confetti, rising motes) and pop-up numbers and words.
 *
 * These are the kit's own, made from plain pixels and the game's digit
 * art; the game's particle effects (its efx scripts) are not reproduced.
 *
 * Everything is a pure function of its arguments and the tick: nothing is
 * stored between frames, the same call gives the same pixels, and a
 * paused or rewound tick shows the matching moment. All drawing is
 * bounded by CLIP and the canvas and takes any coordinates. Colours are
 * premultiplied RGBA (UI_RGBA). */
#ifndef PORT_KIT_VFX_H
#define PORT_KIT_VFX_H

#include "kit_draw.h"

/* ---- light (added to what is there, so it brightens) */
/* A soft round light at CX, CY: COLOR at the centre falling to nothing at
 * RADIUS (1-512), scaled by STRENGTH of 256. */
void kit_glow(Canvas *c, UiRect clip, int cx, int cy, int radius, unsigned int color, int strength);
/* A ring of RADIUS and THICKNESS in COLOR, soft at both edges. */
void kit_ring(Canvas *c, UiRect clip, int cx, int cy, int radius, int thickness, unsigned int color, int strength);
/* A ring growing from 0 to MAX_RADIUS over DURATION ticks, thinning and
 * fading as it goes. Returns 1 while it shows. */
int kit_shockwave(Canvas *c, UiRect clip, int cx, int cy, int tick, int duration, int max_radius, unsigned int color);
/* COUNT (1-32) rays of light turning about CX, CY out to RADIUS, one turn
 * every PERIOD ticks (0 = still). */
void kit_rays(Canvas *c, UiRect clip, int cx, int cy, int radius, int count, unsigned int tick, int period,
              unsigned int color, int strength);

/* A blade's sweep about CX, CY: a crescent of RADIUS from angle FROM
 * through SWEEP (1024 to a turn, clockwise on screen; negative the other
 * way), drawn over DURATION ticks: the edge runs ahead, the tail thins and
 * fades behind it. Returns 1 while it shows. */
int kit_slash(Canvas *c, UiRect clip, int cx, int cy, int radius, int from, int sweep, int tick, int duration,
              unsigned int color);
/* A jagged bolt of light from X0, Y0 to X1, Y1 with a glow about it. SEED
 * picks its shape: change it every few ticks and it crackles. */
void kit_bolt(Canvas *c, UiRect clip, int x0, int y0, int x1, int y1, unsigned int seed, unsigned int color, int strength);
/* Bloom over R: what is brighter than THRESHOLD (0-255) there, blurred by
 * RADIUS (1-8) and added back, STRENGTH of 256. */
void kit_bloom(Canvas *c, UiRect clip, UiRect r, int threshold, int radius, int strength);

/* ---- the camera (these move what is already drawn in R) */
/* R magnified about CX, CY by SCALE of 256 (256-2048; nearest texel, so
 * whole multiples stay crisp): a punch-in on a hit. */
void kit_zoom(Canvas *c, UiRect clip, UiRect r, int cx, int cy, int scale);
/* Red and blue pulled apart by AMOUNT pixels (0-16) sideways over R, as
 * through a cheap lens: a jolt. */
void kit_aberration(Canvas *c, UiRect clip, UiRect r, int amount);
/* COUNT (1-128) streaks rushing out from CX, CY past INNER to the edges
 * of R, flickering by the tick: speed, or a blow about to land. */
void kit_speedlines(Canvas *c, UiRect clip, UiRect r, int cx, int cy, int inner, int count, unsigned int tick,
                    unsigned int color, int strength);

/* ---- particles */
typedef enum {
    KIT_PARTICLE_SPARKLE,   /* twinkles that come and go across the area; loops */
    KIT_PARTICLE_EMBERS,    /* motes rising from the area's bottom, swaying; loops */
    KIT_PARTICLE_MOTES,     /* slow drifting dust in light; loops */
    KIT_PARTICLE_RAIN,      /* streaks falling across the area; loops */
    KIT_PARTICLE_SNOW,      /* flakes drifting down; loops */
    KIT_PARTICLE_CONFETTI,  /* coloured flecks tumbling down; loops */
    KIT_PARTICLE_HEAL,      /* plus signs rising and fading; loops */
    KIT_PARTICLE_BURST,     /* thrown out from the area's centre, falling; once */
    KIT_PARTICLE_DUST,      /* puffs spreading low from the centre; once */
    KIT_PARTICLE_COUNT,
} KitParticleKind;

typedef struct {
    KitParticleKind kind;
    UiRect area;            /* where they live (looping kinds) or start (BURST, DUST: its centre) */
    int count;              /* particles, 1-512 */
    unsigned int seed;      /* a different seed is a different arrangement */
    unsigned int color[2];  /* each particle takes a colour between these */
    int life;               /* ticks a particle lasts (a loop's period); 0 = the kind's own */
    int speed;              /* of 256: 256 the kind's own pace */
    int size;               /* 1-4: 1 the kind's own */
    int additive;           /* add light instead of painting */
} KitEmitter;

/* KIND over AREA with the kind's own count, colours, life and blending. */
KitEmitter kit_emitter(KitParticleKind kind, UiRect area);
/* The emitter's particles at TICK (for BURST and DUST, ticks since it went
 * off). Returns how many were alive. */
int kit_particles(Canvas *c, UiRect clip, const KitEmitter *e, int tick);
/* Ticks a one-shot kind lasts in all (0 for a looping kind). */
int kit_emitter_duration(const KitEmitter *e);

/* ---- pop-ups */
typedef enum {
    KIT_POPUP_DAMAGE,   /* hops up and settles, white */
    KIT_POPUP_HEAL,     /* floats up, green */
    KIT_POPUP_CRITICAL, /* a bigger hop with a shake, gold */
    KIT_POPUP_MISS,     /* drifts aside, grey */
    KIT_POPUP_COUNT,
} KitPopupKind;

enum { KIT_POPUP_TICKS = 54 };

/* Where a pop-up is at TICK since it appeared: its offset from its anchor
 * and its alpha (0-255). Returns 1 while it shows (0 .. KIT_POPUP_TICKS - 1). */
int kit_popup_at(KitPopupKind kind, int tick, int *dx, int *dy, int *alpha);
/* VALUE in the battle digits, centred on X, Y. Returns 1 while it shows.
 * Needs the ROM (the digit art). */
int kit_popup_number(Canvas *c, UiRect clip, int x, int y, long value, KitPopupKind kind, int tick);
/* One line of MARKUP the same way, in font block INK. */
int kit_popup_text(Canvas *c, UiRect clip, int x, int y, const char *markup, int ink, KitPopupKind kind, int tick);

/* Sine of ANGLE (1024 to a turn) as a fraction of 256, and cosine: whole
 * numbers only and no ROM, so the same everywhere (kit_anim.h has the
 * game's own table). */
int kit_vfx_sin(int angle);
int kit_vfx_cos(int angle);

#endif
