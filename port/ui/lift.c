#include "lift.h"

static unsigned int rgb6_rgba(unsigned int c)
{
    unsigned int r = c & 63, g = (c >> 6) & 63, b = (c >> 12) & 63;
    return UI_RGBA(r << 2 | r >> 4, g << 2 | g >> 4, b << 2 | b >> 4, 255);
}

/* Whether a chosen layer is opaque at this pixel (inside its window). */
static int covered(ComposePixel p, unsigned int mask)
{
    unsigned int window = (p.object >> 24) & 31;
    if ((mask & LIFT_OBJ) && (window & 16) && (p.object & 0x8000))
        return 1;
    unsigned int layers[4] = {p.layers01 & 65535, p.layers01 >> 16, p.layers23 & 65535, p.layers23 >> 16};
    for (int bg = 0; bg < 4; bg++)
        if ((mask & (1u << bg)) && (window & (1u << bg)) && (layers[bg] & 0x8000))
            return 1;
    return 0;
}

void lift_layers(Canvas *c, const ComposeFrame *frame, int engine, UiRect src, int x, int y, unsigned int mask)
{
    src = ui_rect_intersect(src, (UiRect){0, 0, COMPOSE_WIDTH, COMPOSE_HEIGHT});
    for (int sy = src.y; sy < src.y + src.h; sy++) {
        int ty = y + sy - src.y;
        if (ty < 0 || ty >= UI_H)
            continue;
        ComposeLine line = frame->scanlines[engine][sy];
        if (line.display != COMPOSE_BGOBJ)
            continue;
        for (int sx = src.x; sx < src.x + src.w; sx++) {
            int tx = x + sx - src.x;
            if (tx < 0 || tx >= UI_W)
                continue;
            ComposePixel p = frame->pixels[engine][sy][sx];
            if (!covered(p, mask))
                continue;
            /* Keep the window bits of the chosen layers and the effects bit. */
            p.object = (p.object & ~(31u << 24)) | ((((p.object >> 24) & 31) & mask) << 24) |
                       (p.object & (32u << 24));
            c->px[ty][tx] = rgb6_rgba(compose_brightness(compose_bgobj(line, p), line.brightness));
        }
    }
}

unsigned int lift_backdrop(const ComposeFrame *frame, int engine, int y)
{
    ComposeLine line = frame->scanlines[engine][y < 0 ? 0 : y >= COMPOSE_HEIGHT ? COMPOSE_HEIGHT - 1 : y];
    return rgb6_rgba(compose_brightness(line.backdrop, line.brightness));
}
