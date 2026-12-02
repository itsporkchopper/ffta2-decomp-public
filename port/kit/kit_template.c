/* Scene templates: see kit_template.h. */
#include "kit_template.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "kit_scene.h"
#include "kit_vfx.h"

enum { MAX_DEPTH = 48, MAX_NAME = 64, MAX_SOURCE = 1 << 20 };

typedef struct {
    const char *p;
    const KitVar *vars;
    int count;
    unsigned int tick;
    int depth;
    int failed;
} Eval;

/* Arithmetic that cannot overflow into undefined behaviour: values stay
 * within +-2^40, far past any coordinate or tick. */
static long long bound(long long v)
{
    const long long limit = 1LL << 40;
    return v > limit ? limit : v < -limit ? -limit : v;
}

static long long wide_product(long long a, long long b)
{
    const __int128 limit = (__int128)1 << 40;
    __int128 v = (__int128)a * b;
    return (long long)(v > limit ? limit : v < -limit ? -limit : v);
}

static int name_char(int ch, int first)
{
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || ch == '_' || (!first && ch >= '0' && ch <= '9');
}

static const char *lookup(const KitVar *vars, int count, const char *name, unsigned int tick, char *scratch, int size)
{
    for (int i = 0; vars && i < count; i++)
        if (vars[i].name && strcmp(vars[i].name, name) == 0)
            return vars[i].value ? vars[i].value : "";
    if (strcmp(name, "tick") == 0)
        snprintf(scratch, (size_t)size, "%u", tick);
    else if (strcmp(name, "width") == 0)
        snprintf(scratch, (size_t)size, "%d", UI_W);
    else if (strcmp(name, "height") == 0)
        snprintf(scratch, (size_t)size, "%d", UI_H);
    else
        return NULL;
    return scratch;
}

static int number_text(const char *s, long long *out)
{
    while (*s == ' ')
        s++;
    if (!*s)
        return -1;
    char *end;
    long long v = strtoll(s, &end, 0);
    while (*end == ' ')
        end++;
    if (*end)
        return -1;
    *out = bound(v);
    return 0;
}

static void spaces(Eval *e)
{
    while (*e->p == ' ' || *e->p == '\t')
        e->p++;
}

static long long compare(Eval *e);

static long long ramp(long long a, long long b, long long t, long long d, int shape)
{
    if (d <= 0 || t >= d)
        return b;
    if (t <= 0)
        return a;
    long long span = b - a;
    if (shape == 1) { /* slowing in: 1 - (1 - t/d)^2 */
        long long left = d - t;
        return b - bound(span * left / d) * left / d;
    }
    if (shape == 2) { /* overshoot: a tenth past b at three quarters, then back */
        long long over = span / 10, turn = d * 3 / 4;
        if (turn <= 0)
            return b;
        if (t < turn) {
            long long left = turn - t;
            return (b + over) - bound((span + over) * left / turn) * left / turn;
        }
        return b + over - over * (t - turn) / (d - turn);
    }
    return a + span * t / d;
}

static long long call(Eval *e, const char *name)
{
    long long arg[4] = {0, 0, 0, 0};
    int n = 0;
    spaces(e);
    if (*e->p != ')') {
        for (;;) {
            long long v = compare(e);
            if (n < 4)
                arg[n] = v;
            n++;
            spaces(e);
            if (*e->p != ',')
                break;
            e->p++;
        }
    }
    if (*e->p != ')') {
        e->failed = 1;
        return 0;
    }
    e->p++;
    static const struct {
        const char *name;
        int args;
    } table[] = {{"min", 2}, {"max", 2}, {"abs", 1}, {"clamp", 3}, {"if", 3}, {"lerp", 4}, {"ease", 4},
                 {"back", 4}, {"ping", 3}, {"loop", 2}, {"step", 2}, {"wave", 3}, {"hop", 3}, {"rand", 2}, {"shake", 3}};
    int which = -1;
    for (int i = 0; i < (int)(sizeof table / sizeof table[0]); i++)
        if (strcmp(name, table[i].name) == 0)
            which = i;
    if (which < 0 || n != table[which].args) {
        e->failed = 1;
        return 0;
    }
    switch (which) {
    case 0: return arg[0] < arg[1] ? arg[0] : arg[1];
    case 1: return arg[0] > arg[1] ? arg[0] : arg[1];
    case 2: return arg[0] < 0 ? -arg[0] : arg[0];
    case 3: return arg[1] > arg[2] ? arg[1] : arg[0] < arg[1] ? arg[1] : arg[0] > arg[2] ? arg[2] : arg[0];
    case 4: return arg[0] ? arg[1] : arg[2];
    case 5: return ramp(arg[0], arg[1], arg[2], arg[3], 0);
    case 6: return ramp(arg[0], arg[1], arg[2], arg[3], 1);
    case 7: return ramp(arg[0], arg[1], arg[2], arg[3], 2);
    case 8: { /* ping(t, period, n) */
        if (arg[1] <= 1)
            return 0;
        long long t = arg[0] % arg[1], half = arg[1] / 2;
        if (t < 0)
            t += arg[1];
        if (half <= 0)
            return 0;
        return t <= half ? arg[2] * t / half : arg[2] * (arg[1] - t) / (arg[1] - half);
    }
    case 9: { /* loop(t, period) */
        if (arg[1] <= 0) {
            e->failed = 1;
            return 0;
        }
        long long t = arg[0] % arg[1];
        return t < 0 ? t + arg[1] : t;
    }
    case 10: { /* step(t, n): floor division */
        if (arg[1] == 0) {
            e->failed = 1;
            return 0;
        }
        long long q = arg[0] / arg[1];
        return (arg[0] % arg[1] != 0 && ((arg[0] < 0) != (arg[1] < 0))) ? q - 1 : q;
    }
    case 11:   /* wave(t, period, n): n x sine */
    case 12: { /* hop(t, period, n): n x the arch of a half sine, one each period */
        if (arg[1] <= 0) {
            e->failed = 1;
            return 0;
        }
        long long t = arg[0] % arg[1];
        if (t < 0)
            t += arg[1];
        int angle = (int)(t * (which == 11 ? 1024 : 512) / arg[1]);
        return wide_product(arg[2], kit_vfx_sin(angle)) / 256;
    }
    case 13: { /* rand(seed, n): the same 0..n-1 for the same seed */
        if (arg[1] <= 0) {
            e->failed = 1;
            return 0;
        }
        unsigned int v = (unsigned int)arg[0] ^ (unsigned int)((unsigned long long)arg[0] >> 32);
        v ^= v >> 16, v *= 0x7feb352du, v ^= v >> 15, v *= 0x846ca68bu, v ^= v >> 16;
        return (long long)(v % (unsigned long long)arg[1]);
    }
    default: { /* shake(t, d, n): within +-n, dying away over d from t = 0 */
        if (arg[0] < 0 || arg[1] <= 0 || arg[0] >= arg[1])
            return 0;
        unsigned int v = (unsigned int)arg[0] * 0x9e3779b9u;
        v ^= v >> 16, v *= 0x7feb352du, v ^= v >> 15;
        long long span = wide_product(arg[2] < 0 ? -arg[2] : arg[2], arg[1] - arg[0]) / arg[1];
        return span > 0 ? (long long)(v % (unsigned long long)(2 * span + 1)) - span : 0;
    }
    }
}

static long long primary(Eval *e)
{
    spaces(e);
    if (++e->depth > MAX_DEPTH) {
        e->failed = 1;
        e->depth--;
        return 0;
    }
    long long v = 0;
    if (*e->p == '(') {
        e->p++;
        v = compare(e);
        spaces(e);
        if (*e->p == ')')
            e->p++;
        else
            e->failed = 1;
    } else if (*e->p == '-') {
        e->p++;
        v = -primary(e);
    } else if (*e->p >= '0' && *e->p <= '9') {
        char *end;
        v = bound(strtoll(e->p, &end, 0));
        e->p = end;
    } else if (name_char((unsigned char)*e->p, 1)) {
        char name[MAX_NAME], scratch[32];
        int n = 0;
        while (name_char((unsigned char)*e->p, 0)) {
            if (n < MAX_NAME - 1)
                name[n++] = *e->p;
            e->p++;
        }
        name[n] = 0;
        spaces(e);
        if (*e->p == '(') {
            e->p++;
            v = call(e, name);
        } else {
            const char *text = lookup(e->vars, e->count, name, e->tick, scratch, sizeof scratch);
            if (!text || number_text(text, &v) != 0)
                e->failed = 1, v = 0;
        }
    } else
        e->failed = 1;
    e->depth--;
    return bound(v);
}

static long long product(Eval *e)
{
    long long v = primary(e);
    for (;;) {
        spaces(e);
        char op = *e->p;
        if (op != '*' && op != '/' && op != '%')
            return v;
        e->p++;
        long long r = primary(e);
        if (op == '*')
            v = wide_product(v, r);
        else if (r == 0)
            e->failed = 1, v = 0;
        else
            v = op == '/' ? v / r : v % r;
    }
}

static long long sum(Eval *e)
{
    long long v = product(e);
    for (;;) {
        spaces(e);
        char op = *e->p;
        if (op != '+' && op != '-')
            return v;
        e->p++;
        long long r = product(e);
        v = bound(op == '+' ? v + r : v - r);
    }
}

static long long compare(Eval *e)
{
    if (++e->depth > MAX_DEPTH) {
        e->failed = 1;
        e->depth--;
        return 0;
    }
    long long v = sum(e);
    for (;;) {
        spaces(e);
        const char *p = e->p;
        int op = 0;
        if (p[0] == '<' && p[1] == '=')
            op = 1, e->p += 2;
        else if (p[0] == '>' && p[1] == '=')
            op = 2, e->p += 2;
        else if (p[0] == '=' && p[1] == '=')
            op = 3, e->p += 2;
        else if (p[0] == '!' && p[1] == '=')
            op = 4, e->p += 2;
        else if (p[0] == '<')
            op = 5, e->p += 1;
        else if (p[0] == '>')
            op = 6, e->p += 1;
        else
            break;
        long long r = sum(e);
        v = op == 1 ? v <= r : op == 2 ? v >= r : op == 3 ? v == r : op == 4 ? v != r : op == 5 ? v < r : v > r;
    }
    e->depth--;
    return v;
}

int kit_template_eval(const char *expr, const KitVar *vars, int count, unsigned int tick, long long *out)
{
    if (!expr || !out)
        return -1;
    Eval e = {expr, vars, count < 0 ? 0 : count, tick, 0, 0};
    long long v = compare(&e);
    spaces(&e);
    if (*e.p)
        e.failed = 1;
    *out = e.failed ? 0 : v;
    return e.failed ? -1 : 0;
}

typedef struct {
    char *s;
    size_t n, cap;
    int failed;
} Out;

static void put(Out *o, const char *text, size_t n)
{
    if (o->failed)
        return;
    if (o->n + n + 1 > o->cap) {
        size_t cap = o->cap ? o->cap : 256;
        while (cap < o->n + n + 1)
            cap *= 2;
        char *s = cap > (size_t)MAX_SOURCE * 4 ? NULL : realloc(o->s, cap);
        if (!s) {
            o->failed = 1;
            return;
        }
        o->s = s, o->cap = cap;
    }
    memcpy(o->s + o->n, text, n);
    o->n += n;
    o->s[o->n] = 0;
}

static char *expand(const char *source, const KitVar *vars, int count, unsigned int tick, int *errors, int depth);

char *kit_template_expand(const char *source, const KitVar *vars, int count, unsigned int tick, int *errors)
{
    return expand(source, vars, count, tick, errors, 0);
}

static char *expand(const char *source, const KitVar *vars, int count, unsigned int tick, int *errors, int depth)
{
    if (errors)
        *errors = 0;
    if (!source || strlen(source) > MAX_SOURCE || depth > 8)
        return NULL;
    if (count < 0)
        count = 0;
    Out o = {NULL, 0, 0, 0};
    put(&o, "", 0);
    int bad = 0;
    const char *p = source;
    while (*p && !o.failed) {
        const char *d = strchr(p, '$');
        if (!d) {
            put(&o, p, strlen(p));
            break;
        }
        put(&o, p, (size_t)(d - p));
        p = d + 1;
        if (*p == '$') {
            put(&o, "$", 1);
            p++;
        } else if (*p == '(') {
            /* the expression runs to the matching parenthesis on this line */
            int depth = 0;
            const char *q = p;
            for (; *q && *q != '\n'; q++) {
                if (*q == '(')
                    depth++;
                else if (*q == ')' && --depth == 0)
                    break;
            }
            if (*q != ')') {
                bad++;
                p = q;
                continue;
            }
            size_t n = (size_t)(q - p - 1);
            char *expr = malloc(n + 1);
            if (!expr) {
                o.failed = 1;
                break;
            }
            memcpy(expr, p + 1, n);
            expr[n] = 0;
            long long v = 0;
            /* variables written with $ inside the expression are filled in first */
            int inner = 0;
            char *filled = strchr(expr, '$') ? expand(expr, vars, count, tick, &inner, depth + 1) : NULL;
            if (inner || (strchr(expr, '$') && !filled) || kit_template_eval(filled ? filled : expr, vars, count, tick, &v) != 0)
                bad++, v = 0;
            free(filled);
            free(expr);
            char text[32];
            put(&o, text, (size_t)snprintf(text, sizeof text, "%lld", v));
            p = q + 1;
        } else {
            int braced = *p == '{';
            const char *q = p + braced;
            char name[MAX_NAME], scratch[32];
            int n = 0;
            while (name_char((unsigned char)*q, n == 0)) {
                if (n < MAX_NAME - 1)
                    name[n++] = *q;
                q++;
            }
            name[n] = 0;
            const char *fallback = NULL, *fallback_end = NULL;
            if (braced && n && *q == '|') {
                fallback = q + 1;
                while (*q && *q != '}' && *q != '\n')
                    q++;
                fallback_end = q;
            }
            if (n == 0 || (braced && *q != '}')) {
                /* not a variable: a lone $ stays as written */
                put(&o, "$", 1);
                if (braced || n)
                    bad++;
                continue;
            }
            const char *value = lookup(vars, count, name, tick, scratch, sizeof scratch);
            if (value)
                put(&o, value, strlen(value));
            else if (fallback)
                put(&o, fallback, (size_t)(fallback_end - fallback));
            else
                bad++;
            p = q + braced;
        }
    }
    if (o.failed) {
        free(o.s);
        return NULL;
    }
    if (errors)
        *errors = bad;
    return o.s;
}

int kit_template_draw(Canvas *c, UiRect clip, const char *source, const KitVar *vars, int count, unsigned int tick,
                      char *error, int error_size)
{
    if (error && error_size > 0)
        error[0] = 0;
    int bad = 0;
    char *text = kit_template_expand(source, vars, count, tick, &bad);
    if (!text)
        return -1;
    int failed = kit_scene_draw(c, clip, text, tick, error, error_size);
    free(text);
    if (failed < 0)
        return failed;
    if (bad && failed == 0 && error && error_size > 0)
        snprintf(error, (size_t)error_size, "%d template value(s) failed to expand", bad);
    return failed + bad;
}

int kit_template_draw_file(Canvas *c, UiRect clip, const char *path, const KitVar *vars, int count, unsigned int tick,
                           char *error, int error_size)
{
    FILE *f = path ? fopen(path, "rb") : NULL;
    if (!f)
        return -1;
    char *source = malloc(MAX_SOURCE + 1);
    size_t n = source ? fread(source, 1, MAX_SOURCE, f) : 0;
    int too_long = source && n == (size_t)MAX_SOURCE && fgetc(f) != EOF;
    fclose(f);
    if (!source || too_long) {
        free(source);
        return -1;
    }
    source[n] = 0;
    int result = kit_template_draw(c, clip, source, vars, count, tick, error, error_size);
    free(source);
    return result;
}
