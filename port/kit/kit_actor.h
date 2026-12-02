/* A unit sprite dressed for a composed screen: kit_sprite_draw's picture
 * with a ground shadow, an outline, a hit flash, zoom and squash, a lift
 * off the ground and afterimages, plus the motions that drive them (a
 * hop along a path, a squash on landing, a hit recoil).
 *
 * The sprite's pixels are the game's (kit_sprite.h). The dressing and the
 * motions are the kit's own; the game's battle actor movement is not
 * reproduced. Everything is a pure function of its arguments. Needs the
 * ROM. */
#ifndef PORT_KIT_ACTOR_H
#define PORT_KIT_ACTOR_H

#include "kit_sprite.h"

enum {
    KIT_ACTOR_ONE = 256,      /* scale 1 */
    KIT_ACTOR_CELL_W = 192,   /* the sprite is taken from a box this size about its draw point; */
    KIT_ACTOR_CELL_H = 192,   /* anything it draws outside is cut */
    KIT_ACTOR_FOOT_X = 96,    /* the draw point in the box */
    KIT_ACTOR_FOOT_Y = 144,
    KIT_ACTOR_TRAIL_MAX = 6,
};

typedef struct {
    int set, anim;            /* as kit_sprite_draw */
    int palette, flags;
    int scale_x, scale_y;     /* of 256, about the draw point; 0 = 256. Whole multiples stay crisp */
    int lift;                 /* pixels off the ground: the sprite rises, its shadow stays and shrinks */
    int shadow;               /* ground shadow alpha 0-255 (0 none) */
    unsigned int outline;     /* premultiplied colour of a one-texel outline; 0 none */
    unsigned int flash_color; /* premultiplied, opaque */
    int flash;                /* 0-256: how far every texel goes to flash_color */
    unsigned int tint;        /* straight RGBA multiplied in; 0 = none */
    int gray;                 /* 0-256: how far its colours go to grey (stone) */
    int dissolve;             /* 0-256: how much of it has broken away, texel by texel in a
                                 4 x 4 ordered pattern (256 = gone) */
    int alpha;                /* 0-255; 0 = 255 (use hidden to draw nothing) */
    int hidden;
    int trail;                /* afterimages, 0-KIT_ACTOR_TRAIL_MAX */
    int trail_dx, trail_dy;   /* each one this much further back */
    int trail_ticks;          /* and this many ticks earlier in the animation */
    unsigned int trail_tint;  /* straight RGBA; 0 = the sprite's own colours */
} KitActor;

/* SET's animation ANIM, plain: scale 1, a shadow, nothing else. */
KitActor kit_actor(int set, int anim, int palette, int flags);
/* The actor with its draw point at X, Y. Returns 1 when something of the
 * sprite was drawn. */
int kit_actor_draw(Canvas *c, UiRect clip, int x, int y, const KitActor *a, unsigned int tick);

/* ---- motions: set an actor's fields from a tick */
/* Along FROM -> TO over DURATION ticks in hops of HOP_TICKS, each HEIGHT
 * pixels high: the position and the lift at TICK. Returns 1 while moving;
 * before tick 0 the start, at and after DURATION the end. */
int kit_actor_hop(int x0, int y0, int x1, int y1, int tick, int duration, int hop_ticks, int height,
                  int *x, int *y, int *lift);
/* Squash and stretch for a landing at tick 0 over DURATION ticks: wide and
 * short, then tall, then settled (256, 256 outside 0 .. DURATION - 1). */
void kit_actor_squash(int tick, int duration, int amount, int *scale_x, int *scale_y);
/* A hit at tick 0: the flash amount (256 falling to 0 over DURATION) and
 * a recoil offset that springs back. Returns 1 while it lasts. */
int kit_actor_hit(int tick, int duration, int strength, int *flash, int *dx);
/* A steady float: the lift at TICK, bobbing AMOUNT pixels every PERIOD. */
int kit_actor_bob(unsigned int tick, int period, int amount);

#endif
