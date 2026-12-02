#include "present_fit.h"

UiFit ui_fit(int window_w, int window_h)
{
    int scale = window_w / UI_W;
    if (window_h / UI_H < scale)
        scale = window_h / UI_H;
    int w, h;
    if (scale >= 1) {
        w = UI_W * scale;
        h = UI_H * scale;
    } else {
        scale = 0;
        w = window_w;
        h = window_w * UI_H / UI_W;
        if (h > window_h) {
            h = window_h;
            w = window_h * UI_W / UI_H;
        }
        if (w < 1) w = 1;
        if (h < 1) h = 1;
    }
    return (UiFit){scale, {(window_w - w) / 2, (window_h - h) / 2, w, h}};
}
