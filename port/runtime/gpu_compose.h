/* Per-pixel operations shared by the CPU compositor and the Metal kernel. */
#ifndef PORT_GPU_COMPOSE_H
#define PORT_GPU_COMPOSE_H

typedef struct {
    unsigned int layers01, layers23; /* two RGB555 plus opacity values per word */
    unsigned int geometry;           /* RGB666 and 5-bit alpha */
    unsigned int object;             /* RGB555, opaque, priority, semi, alpha, window mask */
} ComposePixel;

enum { COMPOSE_OFF, COMPOSE_BGOBJ, COMPOSE_VRAM, COMPOSE_BLANK };

typedef struct {
    unsigned int display;
    unsigned int priority;
    unsigned int effects;
    unsigned int weights;
    unsigned int brightness;
    unsigned int backdrop;
    unsigned int three_d;
    unsigned int three_d_scroll;
    unsigned int raster_serial;
} ComposeLine;

enum { COMPOSE_WIDE_3D_ONLY = 1 }; /* ComposeControl.flags */
typedef struct {
    unsigned int power, output_scale, raster_scale, raster_serial, flags;
} ComposeControl;

enum { COMPOSE_WIDTH = 256, COMPOSE_HEIGHT = 192 };
typedef struct {
    ComposeLine scanlines[2][COMPOSE_HEIGHT];
    ComposePixel pixels[2][COMPOSE_HEIGHT][COMPOSE_WIDTH];
} ComposeFrame;

static inline unsigned int compose_rgb6(unsigned int rgb5)
{
    return (rgb5 & 31) << 1 | ((rgb5 >> 5) & 31) << 7 | ((rgb5 >> 10) & 31) << 13;
}

static inline unsigned int compose_blend(unsigned int a, unsigned int b, unsigned int wa, unsigned int wb,
                                         unsigned int fraction)
{
    unsigned int result = 0, bias = 1u << (fraction - 1);
    for (int shift = 0; shift < 18; shift += 6) {
        unsigned int v = (((a >> shift) & 63) * wa + ((b >> shift) & 63) * wb + bias) >> fraction;
        result |= (v > 63 ? 63 : v) << shift;
    }
    return result;
}

static inline unsigned int compose_fade(unsigned int color, unsigned int weight, int up, unsigned int bias)
{
    unsigned int result = 0;
    for (int shift = 0; shift < 18; shift += 6) {
        unsigned int v = (color >> shift) & 63;
        v = up ? v + (((63 - v) * weight + bias) >> 4) : v - ((v * weight + bias) >> 4);
        result |= v << shift;
    }
    return result;
}

static inline unsigned int compose_bgobj(ComposeLine line, ComposePixel pixel)
{
    unsigned int layers[4] = {pixel.layers01 & 65535, pixel.layers01 >> 16,
                              pixel.layers23 & 65535, pixel.layers23 >> 16};
    unsigned int mask = (pixel.object >> 24) & 63;
    unsigned int c1 = line.backdrop, c2 = line.backdrop;
    int l1 = 5, l2 = 5; /* color effect target IDs */
    for (unsigned int priority = 0; priority < 4 && l2 == 5; priority++) {
        if ((mask & 16) && (pixel.object & 0x8000) && ((pixel.object >> 16) & 3) == priority) {
            if (l1 == 5) { c1 = compose_rgb6(pixel.object); l1 = 4; }
            else { c2 = compose_rgb6(pixel.object); l2 = 4; }
        }
        for (int bg = 0; bg < 4 && l2 == 5; bg++) {
            if (!(mask & (1u << bg)) || !(layers[bg] & 0x8000) || ((line.priority >> (2 * bg)) & 3) != priority)
                continue;
            unsigned int color = bg == 0 && line.three_d ? pixel.geometry & 0x3ffff : compose_rgb6(layers[bg]);
            if (l1 == 5) { c1 = color; l1 = bg; }
            else { c2 = color; l2 = bg; }
        }
    }
    int first = (line.effects >> l1) & 1, second = (line.effects >> (8 + l2)) & 1;
    unsigned int eva = line.weights & 31, evb = (line.weights >> 5) & 31, evy = (line.weights >> 10) & 31;
    if (l1 == 4 && (pixel.object & (1u << 18)) && second) {
        unsigned int alpha = (pixel.object >> 19) & 31;
        return alpha ? compose_blend(c1, c2, alpha, 16 - alpha, 4) : compose_blend(c1, c2, eva, evb, 4);
    }
    if (l1 == 0 && line.three_d && second) {
        unsigned int alpha = (pixel.geometry >> 18 & 31) + 1;
        return compose_blend(c1, c2, alpha, 32 - alpha, 5);
    }
    if ((mask & 32) && first) {
        switch ((line.effects >> 6) & 3) {
        case 1:
            if (second)
                return compose_blend(c1, c2, eva, evb, 4);
            break;
        case 2: return compose_fade(c1, evy, 1, 8);
        case 3: return compose_fade(c1, evy, 0, 7);
        }
    }
    return c1;
}

static inline unsigned int compose_brightness(unsigned int color, unsigned int control)
{
    unsigned int mode = control >> 14, factor = control & 31;
    if (mode == 1 || mode == 2)
        return compose_fade(color, factor > 16 ? 16 : factor, mode == 1, mode == 1 ? 0 : 15);
    return color;
}

static inline unsigned int compose_display(ComposeLine line, ComposePixel pixel)
{
    unsigned int color = 0x3ffff;
    if (line.display == COMPOSE_OFF)
        return color;
    if (line.display == COMPOSE_VRAM)
        color = compose_rgb6(pixel.layers01);
    else if (line.display == COMPOSE_BGOBJ)
        color = compose_bgobj(line, pixel);
    return compose_brightness(color, line.brightness);
}

#endif
