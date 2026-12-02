/* Tile-ordered rasterization of the CPU geometry engine's DS polygons. */
enum { SAMPLE_FOG = 64, SAMPLE_EDGE = 128, SAMPLE_BACK = 256, NO_TRANSLUCENT = 255 };

static uint3 color6(uint packed)
{
    return uint3(packed, packed >> 6, packed >> 12) & 63;
}

static uint pack6(uint3 rgb)
{
    return rgb.r | rgb.g << 6 | rgb.b << 12;
}

static uint3 color5(uint packed)
{
    return uint3(packed, packed >> 5, packed >> 10) & 31;
}

static uint3 expand5(uint packed)
{
    uint3 rgb = color5(packed);
    return select(rgb * 2 + 1, uint3(0), rgb == 0);
}

static uint mix_color(uint a, uint b, uint wa, uint shift)
{
    return pack6((color6(a) * wa + color6(b) * ((1u << shift) - wa)) >> shift);
}

static uint palette_word(device const RasterScene &scene, uint address)
{
    if (address + 1 >= RASTER_PALETTE_BYTES)
        return 0;
    return (scene.palette[address] | uint(scene.palette[address + 1]) << 8) & 0x7fff;
}

static uint texture_byte(device const RasterScene &scene, uint address)
{
    return scene.texture[address & (RASTER_TEXTURE_BYTES - 1)];
}

static int texture_coord(int x, int size, bool repeat, bool flip)
{
    if (!repeat)
        return clamp(x, 0, size - 1);
    if (!flip)
        return x & (size - 1);
    int period = x & (2 * size - 1);
    return period < size ? period : 2 * size - 1 - period;
}

static uint texture_texel(device const RasterScene &scene, device const RasterPolygon &p,
                          int2 coord, thread uint &alpha)
{
    uint param = p.tex_param, format = param >> 26 & 7;
    int width = 8 << (param >> 20 & 7), height = 8 << (param >> 23 & 7);
    int x = texture_coord(coord.x, width, param & 0x10000, param & 0x40000);
    int y = texture_coord(coord.y, height, param & 0x20000, param & 0x80000);
    uint base = (param & 65535) * 8, at = y * width + x;
    uint palette = p.pltt_base * (format == 2 ? 8 : 16), index = 0;
    bool transparent = param & 0x20000000;
    alpha = 31;
    switch (format) {
    case 1: {
        uint v = texture_byte(scene, base + at);
        alpha = (v >> 5) * 4 + (v >> 6);
        index = v & 31;
        break;
    }
    case 2:
        index = texture_byte(scene, base + at / 4) >> ((x & 3) * 2) & 3;
        alpha = !index && transparent ? 0 : 31;
        break;
    case 3:
        index = texture_byte(scene, base + at / 2) >> ((x & 1) * 4) & 15;
        alpha = !index && transparent ? 0 : 31;
        break;
    case 4:
        index = texture_byte(scene, base + at);
        alpha = !index && transparent ? 0 : 31;
        break;
    case 5: {
        uint block = base + ((y >> 2) * (width >> 2) + (x >> 2)) * 4;
        uint bits = texture_byte(scene, block + (y & 3)) >> ((x & 3) * 2) & 3;
        uint info_at = 0x20000 + ((block >> 17 & 3) == 2 ? 0x10000 : 0) + ((block & 0x1ffff) >> 1);
        uint info = texture_byte(scene, info_at) | texture_byte(scene, info_at + 1) << 8;
        uint pal = palette + (info & 0x3fff) * 4, mode = info >> 14;
        if (bits < 2 || mode == 2 || (bits == 2 && mode == 0))
            return palette_word(scene, pal + bits * 2);
        uint3 a = color5(palette_word(scene, pal)), b = color5(palette_word(scene, pal + 2));
        uint3 c;
        if (mode == 3)
            c = bits == 2 ? (5 * a + 3 * b) >> 3 : (3 * a + 5 * b) >> 3;
        else if (mode == 1 && bits == 2)
            c = (a + b) >> 1;
        else {
            alpha = 0;
            return 0;
        }
        return c.r | c.g << 5 | c.b << 10;
    }
    case 6: {
        uint v = texture_byte(scene, base + at);
        index = v & 7;
        alpha = v >> 3;
        break;
    }
    case 7: {
        uint v = texture_byte(scene, base + at * 2) | texture_byte(scene, base + at * 2 + 1) << 8;
        alpha = v & 0x8000 ? 31 : 0;
        return v;
    }
    }
    return palette_word(scene, palette + index * 2);
}

static float3 bilinear_texture(device const RasterScene &scene, device const RasterPolygon &p,
                               float2 st, int2 lo, int2 hi, thread uint &alpha, thread bool &opaque)
{
    int2 coord = int2(floor(st));
    float3 nearest = float3(expand5(texture_texel(scene, p, coord, alpha)));
    opaque = false;
    if (alpha != 31 || any(coord < lo) || any(coord > hi))
        return nearest;

    /* The nearest texel's center is at coord + 0.5. Sample toward its
     * neighbors inside the primitive's UV region. Repeating axes retain
     * their texture wrap behavior. */
    float2 offset = st - float2(coord) - 0.5f;
    int2 adjacent = clamp(coord + select(int2(-1), int2(1), offset >= 0.0f), lo, hi);
    uint alpha_x, alpha_y, alpha_xy;
    uint3 x = expand5(texture_texel(scene, p, int2(adjacent.x, coord.y), alpha_x));
    uint3 y = expand5(texture_texel(scene, p, int2(coord.x, adjacent.y), alpha_y));
    uint3 xy = expand5(texture_texel(scene, p, adjacent, alpha_xy));
    /* Leave the silhouette and the color next to transparent texels intact. */
    if (alpha_x != 31 || alpha_y != 31 || alpha_xy != 31)
        return nearest;

    opaque = true;
    float2 weight = abs(offset);
    float3 row = mix(nearest, float3(x), weight.x);
    float3 neighbor_row = mix(float3(y), float3(xy), weight.x);
    return mix(row, neighbor_row, weight.y);
}

static uint3 sample_texture(device const RasterScene &scene, device const RasterPolygon &p,
                            float2 st, float2x2 footprint, bool filter, thread uint &alpha)
{
    if (!filter)
        return expand5(texture_texel(scene, p, int2(floor(st)), alpha));

    int2 lo = int2(p.texel_min[0], p.texel_min[1]);
    int2 hi = int2(p.texel_max[0], p.texel_max[1]);
    bool opaque;
    float3 center = bilinear_texture(scene, p, st, lo, hi, alpha, opaque);
    float2 size_squared = float2(dot(footprint[0], footprint[0]), dot(footprint[1], footprint[1]));
    if (!opaque || all(size_squared <= 1.0f))
        return uint3(round(center));

    /* Split axes that span multiple texels. Ramp in the offset and cap
     * distant taps so a thin polygon cannot reach far across the image. */
    float2 size = sqrt(size_squared);
    float2 weight = saturate(size - 1.0f) * min(0.25f, 2.0f / max(size, 1.0f));
    float2 dx = footprint[0] * weight.x, dy = footprint[1] * weight.y;
    uint columns = weight.x > 0 ? 2 : 1, rows = weight.y > 0 ? 2 : 1;
    float3 sum = 0;
    for (uint y = 0; y < rows; y++) {
        for (uint x = 0; x < columns; x++) {
            float2 at = st + (x ? dx : -dx) + (y ? dy : -dy);
            at = clamp(at, float2(lo) + 0.5f, float2(hi) + 0.5f);
            uint tap_alpha;
            sum += bilinear_texture(scene, p, at, lo, hi, tap_alpha, opaque);
            if (!opaque)
                return uint3(round(center));
        }
    }
    return uint3(round(sum / float(columns * rows)));
}

static float cross2(float2 a, float2 b)
{
    return a.x * b.y - a.y * b.x;
}

/* Measure the polygon inside a unit sample square and shade its centroid. */
static uint coverage_at(device const RasterPolygon &p, float orientation, uint scale, thread float2 &center)
{
    float2 normals[RASTER_MAX_VERTICES];
    float distances[RASTER_MAX_VERTICES], radii[RASTER_MAX_VERTICES];
    bool partial = false;
    for (int i = 0; i < p.n; i++) {
        const RasterVertex v = p.v[i], next = p.v[(i + 1) % p.n], after = p.v[(i + 2) % p.n];
        float2 normal = orientation * float2(v.y - next.y, next.x - v.x);
        if (dot(normal, float2(after.x - v.x, after.y - v.y)) < 0)
            return 32; /* a folded quad uses its triangle fan */
        float bias = -(normal.x * v.x + normal.y * v.y);
        normals[i] = normal / float(scale);
        distances[i] = normal.x * center.x + normal.y * center.y + bias;
        radii[i] = (fabs(normals[i].x) + fabs(normals[i].y)) * 0.5f;
        partial |= distances[i] < radii[i];
    }
    if (!partial)
        return 32;
    for (int i = 0; i < p.n; i++)
        if (distances[i] <= -radii[i] && radii[i] > 0)
            return 0;

    float2 points[2][RASTER_MAX_VERTICES + 4];
    points[0][0] = float2(-0.5f, -0.5f);
    points[0][1] = float2(0.5f, -0.5f);
    points[0][2] = float2(0.5f, 0.5f);
    points[0][3] = float2(-0.5f, 0.5f);
    int n = 4, ping = 0;
    for (int i = 0; i < p.n; i++) {
        if (distances[i] >= radii[i])
            continue;
        thread float2 *src = points[ping], *dst = points[ping ^ 1];
        float2 previous = src[n - 1];
        float before = normals[i].x * previous.x + normals[i].y * previous.y + distances[i];
        int count = 0;
        for (int j = 0; j < n; j++) {
            float2 point = src[j];
            float after = normals[i].x * point.x + normals[i].y * point.y + distances[i];
            if ((before < 0) != (after < 0) && before != 0 && after != 0)
                dst[count++] = previous + (point - previous) * (before / (before - after));
            if (after >= 0)
                dst[count++] = point;
            previous = point;
            before = after;
        }
        if (count < 3)
            return 0;
        n = count;
        ping ^= 1;
    }
    float area = 0;
    float2 centroid = 0;
    for (int i = 0; i < n; i++) {
        float2 a = points[ping][i], b = points[ping][(i + 1) % n];
        float cross = cross2(a, b);
        area += cross;
        centroid += (a + b) * cross;
    }
    uint coverage = area > 0 ? min(uint(area * 16 + 0.5f), 32u) : 0;
    if (coverage)
        center += centroid / (3 * area * float(scale));
    return coverage;
}

static bool is_edge(device const RasterPolygon &p, float2 at, float orientation, uint scale)
{
    for (int i = 0; i < p.n; i++) {
        const RasterVertex a = p.v[i], b = p.v[(i + 1) % p.n];
        float2 direction = float2(b.x - a.x, b.y - a.y);
        if (orientation * cross2(direction, at - float2(a.x, a.y)) <
            max(fabs(direction.x), fabs(direction.y)) / float(scale))
            return true;
    }
    return false;
}

static int fixed_lerp(int a, int b, int step, int span)
{
    if (a <= b)
        return a + int((long(b) - a) * step / span);
    return b + int((long(a) - b) * (span - step) / span);
}

static bool rectangle_st(device const RasterPolygon &p, uint2 id, uint scale, float2 at, bool minify,
                         thread float2 &st, thread float2x2 &footprint)
{
    uint indices = p.texture_corners;
    if (!indices)
        return false;
    float left = p.v[indices & 3].x, right = p.v[indices >> 2 & 3].x;
    float top = p.ymin, bottom = p.ymax;
    int2 corners[4];
    for (uint i = 0; i < 4; i++) {
        const RasterVertex v = p.v[indices >> (2 * i) & 3];
        corners[i] = int2(v.s * 16, v.t * 16);
    }
    if (scale > 1) {
        float2 inverse_span = 1.0f / float2(right - left, bottom - top);
        float2 uv = (at - float2(left, top)) * inverse_span;
        float2 upper = mix(float2(corners[0]), float2(corners[1]), uv.x);
        float2 lower = mix(float2(corners[2]), float2(corners[3]), uv.x);
        st = mix(upper, lower, uv.y) / 16.0f;
        if (minify) {
            float2 dx = mix(float2(corners[1]) - float2(corners[0]), float2(corners[3]) - float2(corners[2]), uv.y);
            footprint = float2x2(dx * inverse_span.x, (lower - upper) * inverse_span.y) / (16.0f * scale);
        }
        return true;
    }
    int row = int(id.y) - int(top), h = int(bottom - top);
    int col = int(id.x) - int(left), w = int(right - left);
    int2 l = int2(fixed_lerp(corners[0].x, corners[2].x, row, h), fixed_lerp(corners[0].y, corners[2].y, row, h));
    int2 r = int2(fixed_lerp(corners[1].x, corners[3].x, row, h), fixed_lerp(corners[1].y, corners[3].y, row, h));
    st = float2(fixed_lerp(l.x, r.x, col, w), fixed_lerp(l.y, r.y, col, w)) / 16.0f;
    return true;
}

static float2x2 triangle_footprint(RasterVertex a, RasterVertex b, RasterVertex c, float2 st,
                                   float inverse_area, float iw, uint scale)
{
    /* Differentiate the perspective divide in units of one output pixel. */
    float inverse = inverse_area / (iw * scale);
    float2 relative_a = (float2(a.s, a.t) - st) * a.w;
    float2 relative_b = (float2(b.s, b.t) - st) * b.w - relative_a;
    float2 relative_c = (float2(c.s, c.t) - st) * c.w - relative_a;
    float2 dx = relative_b * (c.y - a.y) + relative_c * (a.y - b.y);
    float2 dy = relative_b * (a.x - c.x) + relative_c * (b.x - a.x);
    return float2x2(dx, dy) * inverse;
}

static uint shading(uint alpha, uint translucent_id, uint coverage)
{
    return alpha | translucent_id << 5 | coverage << 13;
}

static uint alpha_of(RasterSample p) { return p.shading & 31; }
static uint trans_id(RasterSample p) { return p.shading >> 5 & 255; }
static uint coverage_of(RasterSample p) { return p.shading >> 13 & 31; }

static bool depth_pass(RasterSample dest, float z, bool equal, float range, bool front)
{
    if (equal)
        return fabs(z - dest.depth) <= range;
    return z < dest.depth ||
        (z == dest.depth && front && (dest.flags & SAMPLE_BACK) && trans_id(dest) == NO_TRANSLUCENT);
}

static void translucent(thread RasterSample &dest, uint attr, uint id, uint color, uint alpha, float z,
                        bool shadow, bool blending)
{
    uint old_id = trans_id(dest);
    if (old_id == id || (shadow && old_id == NO_TRANSLUCENT && (dest.flags & 63) == id))
        return;
    if (alpha_of(dest) && blending)
        color = mix_color(color, dest.color, alpha + 1, 5);
    dest.color = color;
    dest.shading = shading(max(alpha_of(dest), alpha), id, coverage_of(dest));
    if (!(attr & 0x8000))
        dest.flags &= ~SAMPLE_FOG;
    if (attr & 0x800)
        dest.depth = z;
}

static uint material_color(device const RasterScene &scene, device const RasterPolygon &p,
                           uint3 vertex_color, float2 st, float2x2 footprint, uint mode,
                           bool textured, bool filter, thread uint &alpha)
{
    uint control = scene.registers.control;
    uint3 toon = 0;
    if (mode == 2) {
        uint tc = scene.registers.toon[vertex_color.r >> 1];
        if (control & 2) {
            vertex_color = vertex_color.rrr;
            toon = color5(tc) * 2;
        } else {
            vertex_color = expand5(tc);
        }
    }
    if (textured) {
        uint tex_alpha;
        uint3 tex = sample_texture(scene, p, st, footprint, filter, tex_alpha);
        if (mode & 1) {
            if (tex_alpha == 31)
                vertex_color = tex;
            else if (tex_alpha != 0)
                vertex_color = (tex * tex_alpha + vertex_color * (31 - tex_alpha)) >> 5;
        } else {
            vertex_color = ((tex + 1) * (vertex_color + 1) - 1) >> 6;
            alpha = ((tex_alpha + 1) * (alpha + 1) - 1) >> 5;
        }
    }
    return pack6(min(vertex_color + toon, uint3(63)));
}

static void raster_pixel(constant RasterTarget &target, device const RasterScene &scene,
                         device const RasterTiles &tiles, uint2 id,
                         thread RasterSample &upper, thread RasterSample &lower)
{
    uint scale = target.scale;
    uint2 sample_id = id + uint2(target.crop, 0);
    uint2 ds = sample_id / scale;
    uint tile = (ds.y / RASTER_TILE_SIZE) * target.tile_columns + ds.x / RASTER_TILE_SIZE;
    device const RasterRegisters &regs = scene.registers;
    uint clear = regs.clear_color;
    upper = {float(regs.clear_depth), pack6(expand5(clear)),
        (clear >> 24 & 63) | ((clear & 0x8000) ? SAMPLE_FOG : 0),
        shading(clear >> 16 & 31, NO_TRANSLUCENT, 31)};
    lower = upper;
    uint stencil = 0, last_run = 0;
    bool aa = regs.control & 16;
    bool blending = regs.control & 8;
    bool testing_alpha = regs.control & 4;
    float range = scene.w_buffer ? 255.0f : 512.0f;
    float2 center = (float2(sample_id) + 0.5f) / float(scale);
    for (uint n = tiles.offsets[tile]; n < tiles.offsets[tile + 1]; n++) {
        device const RasterPrimitive &primitive = scene.primitives[tiles.indices[n]];
        device const RasterPolygon &p = primitive.polygon;
        /* A fractional edge can still cover samples on a partly occupied row. */
        if (ds.y + 1 <= p.ymin || ds.y >= p.ymax)
            continue;
        uint run = primitive.shadow_run[ds.y];
        if (run != last_run) {
            stencil = 0;
            last_run = run;
        }
        uint attr = p.attr, mode = attr >> 4 & 3, polygon_id = attr >> 24 & 63;
        bool mask = mode == 3 && !polygon_id;
        bool shadow = mode == 3 && polygon_id;
        if (shadow && !stencil)
            continue;
        uint alpha = attr >> 16 & 31;
        bool wire = alpha == 0;
        if (wire)
            alpha = 31;
        if (mask && testing_alpha && alpha <= regs.alpha_ref)
            continue;

        RasterVertex a = p.v[0], b, c;
        float2 av = float2(a.x, a.y);
        float orientation = 0;
        float2 at = center;
        uint covered = 32;
        float wa = 0, wb = 0, wc = 0, inverse_area = 0;
        int t;
        for (t = 1; t + 1 < p.n; t++) {
            b = p.v[t];
            c = p.v[t + 1];
            float2 bv = float2(b.x, b.y), cv = float2(c.x, c.y);
            float area = cross2(bv - av, cv - av);
            if (area == 0)
                continue;
            if (orientation == 0) {
                orientation = area > 0 ? 1.0f : -1.0f;
                if (aa)
                    covered = coverage_at(p, orientation, scale, at);
                if (!covered || (wire && covered == 32 && !is_edge(p, at, orientation, scale)))
                    break;
            }
            inverse_area = 1.0f / area;
            wa = cross2(bv - at, cv - at) * inverse_area;
            wb = cross2(cv - at, av - at) * inverse_area;
            wc = 1 - wa - wb;
            if (wa >= 0 && wb >= 0 && wc >= 0)
                break;
        }
        if (t + 1 >= p.n || !covered || (wire && covered == 32 && !is_edge(p, at, orientation, scale)))
            continue;

        float iw = wa * a.w + wb * b.w + wc * c.w;
        float z = scene.w_buffer ? min(16777215.0f, 4096.0f / iw) :
            a.z + wb * (b.z - a.z) + wc * (c.z - a.z);
        bool has_lower = aa && (upper.flags & SAMPLE_EDGE);
        bool equal = attr & 0x4000;
        bool pass_upper = depth_pass(upper, z, equal, range, p.front);
        if (mask) {
            if (!pass_upper)
                stencil = 1;
            if (has_lower && !depth_pass(lower, z, equal, range, p.front))
                stencil |= 2;
            continue;
        }
        uint targets = shadow ? stencil : 3;
        bool use_lower = !(targets & 1) || !pass_upper;
        if (use_lower && (!(targets & 2) || !has_lower || !depth_pass(lower, z, equal, range, p.front)))
            continue;

        float kb = wb * b.w / iw, kc = wc * c.w / iw;
        float3 ar = float3(a.r, a.g, a.b), br = float3(b.r, b.g, b.b), cr = float3(c.r, c.g, c.b);
        uint3 vertex_color = uint3(ar + kb * (br - ar) + kc * (cr - ar)) >> 3;
        uint format = p.tex_param >> 26 & 7;
        bool textured = (regs.control & 1) && format;
        bool filter = scale > 1 && alpha == 31 && format != 1 && format != 6;
        bool minify = filter && p.texture_density_squared > float(scale * scale);
        float2 st = 0;
        float2x2 footprint(0);
        if (textured && !rectangle_st(p, sample_id, scale, at, minify, st, footprint)) {
            st = float2(a.s + kb * (b.s - a.s) + kc * (c.s - a.s),
                        a.t + kb * (b.t - a.t) + kc * (c.t - a.t));
            if (minify)
                footprint = triangle_footprint(a, b, c, st, inverse_area, iw, scale);
        }
        uint rgb = material_color(scene, p, vertex_color, st, footprint, mode, textured, filter, alpha);
        if (!alpha || (testing_alpha && alpha <= regs.alpha_ref))
            continue;
        if (alpha == 31) {
            uint flags = polygon_id | (p.front ? 0 : SAMPLE_BACK) | ((attr & 0x8000) ? SAMPLE_FOG : 0);
            if ((regs.control & 0x30) && (covered < 32 || is_edge(p, at, orientation, scale)))
                flags |= SAMPLE_EDGE;
            RasterSample new_sample = {z, rgb, flags, shading(31, NO_TRANSLUCENT, covered - 1)};
            if (use_lower) {
                lower = new_sample;
            } else {
                if (aa && (flags & SAMPLE_EDGE))
                    lower = upper;
                upper = new_sample;
            }
        } else if (use_lower) {
            translucent(lower, attr, polygon_id, rgb, alpha, z, shadow, blending);
        } else {
            translucent(upper, attr, polygon_id, rgb, alpha, z, shadow, blending);
            if (has_lower && (targets & 2))
                translucent(lower, attr, polygon_id, rgb, alpha, z, shadow, blending);
        }
    }
}

kernel void raster_picture(constant RasterTarget &target [[buffer(0)]],
                           device const RasterScene &scene [[buffer(1)]],
                           device const RasterTiles &tiles [[buffer(2)]],
                           device RasterSample *samples [[buffer(3)]],
                           uint2 id [[thread_position_in_grid]])
{
    if (id.x >= target.width || id.y >= RASTER_HEIGHT * target.scale)
        return;
    RasterSample upper, lower;
    raster_pixel(target, scene, tiles, id, upper, lower);
    uint at = (id.y * target.width + id.x) * 2;
    samples[at] = upper;
    samples[at + 1] = lower;
}

static void fog_pixel(thread RasterSample &p, device const RasterRegisters &regs)
{
    if (!(p.flags & SAMPLE_FOG))
        return;
    uint z = uint(p.depth), shift = regs.control >> 8 & 15;
    uint scaled = z < regs.fog_offset ? 0 : ((z - regs.fog_offset) >> 2) << shift;
    uint index = min(scaled >> 17, 32u), fraction = index == 32 ? 0 : scaled & 0x1ffff;
    uint density = (regs.fog_density[index] * (0x20000 - fraction) +
                    regs.fog_density[index + 1] * fraction) >> 17;
    if (density == 127)
        density = 128;
    uint alpha = ((regs.fog_color >> 16 & 31) * density + alpha_of(p) * (128 - density)) >> 7;
    p.shading = shading(alpha, trans_id(p), coverage_of(p));
    if (!(regs.control & 0x40))
        p.color = mix_color(pack6(expand5(regs.fog_color)), p.color, density, 7);
}

static bool has_edge_coverage(RasterSample p, device const RasterRegisters &regs)
{
    return (regs.control & 16) && (p.flags & SAMPLE_EDGE) && coverage_of(p) < 31;
}

static void blend_coverage(thread RasterSample &p, RasterSample lower, device const RasterRegisters &regs)
{
    if (regs.control & 128)
        fog_pixel(lower, regs);
    uint coverage = coverage_of(p), alpha;
    if (!coverage) {
        p.color = lower.color;
        alpha = alpha_of(lower);
    } else {
        uint weight = coverage + 1;
        if (alpha_of(lower))
            p.color = mix_color(p.color, lower.color, weight, 5);
        alpha = (alpha_of(p) * weight + alpha_of(lower) * (32 - weight)) >> 5;
    }
    p.shading = shading(alpha, trans_id(p), coverage);
}

static uint sample_pixel(RasterSample p, bool wide)
{
    uint owner = trans_id(p) != NO_TRANSLUCENT ? trans_id(p) : p.flags & 63;
    return p.color | alpha_of(p) << 18 | (wide ? owner << 23 : 0);
}

kernel void raster_resolved_picture(constant RasterTarget &target [[buffer(0)]],
                                    device const RasterScene &scene [[buffer(1)]],
                                    device const RasterTiles &tiles [[buffer(2)]],
                                    texture2d<uint, access::write> output [[texture(0)]],
                                    uint2 id [[thread_position_in_grid]])
{
    if (id.x >= target.width || id.y >= RASTER_HEIGHT * target.scale)
        return;
    RasterSample upper, lower;
    raster_pixel(target, scene, tiles, id, upper, lower);
    device const RasterRegisters &regs = scene.registers;
    if (regs.control & 128)
        fog_pixel(upper, regs);
    if (has_edge_coverage(upper, regs))
        blend_coverage(upper, lower, regs);
    output.write(uint4(sample_pixel(upper, target.tile_columns == RASTER_WIDE_TILE_COLS)), id);
}

kernel void resolve_picture(constant RasterTarget &target [[buffer(0)]],
                            device const RasterScene &scene [[buffer(1)]],
                            device const RasterSample *samples [[buffer(2)]],
                            texture2d<uint, access::write> output [[texture(0)]],
                            uint2 id [[thread_position_in_grid]])
{
    uint scale = target.scale, width = target.width, height = RASTER_HEIGHT * scale;
    if (id.x >= width || id.y >= height)
        return;
    uint at = (id.y * width + id.x) * 2;
    RasterSample p = samples[at];
    device const RasterRegisters &regs = scene.registers;
    if ((regs.control & RASTER_EDGE_MARKING) && (p.flags & SAMPLE_EDGE)) {
        const int2 directions[4] = {int2(-1, 0), int2(1, 0), int2(0, -1), int2(0, 1)};
        uint polygon_id = p.flags & 63;
        for (int i = 0; i < 4; i++) {
            int2 neighbor = int2(id) + directions[i];
            bool inside = all(neighbor >= 0) && neighbor.x < int(width) && neighbor.y < int(height);
            uint other_id = regs.clear_color >> 24 & 63;
            float other_depth = float(regs.clear_depth);
            if (inside) {
                RasterSample other = samples[(neighbor.y * width + neighbor.x) * 2];
                other_id = other.flags & 63;
                other_depth = other.depth;
            }
            if (other_id != polygon_id && other_depth > p.depth) {
                p.color = pack6(expand5(regs.edge_colors[polygon_id >> 3]));
                p.shading = shading(alpha_of(p), trans_id(p), 16);
                break;
            }
        }
    }
    if (regs.control & 128)
        fog_pixel(p, regs);
    if (has_edge_coverage(p, regs))
        blend_coverage(p, samples[at + 1], regs);
    output.write(uint4(sample_pixel(p, target.tile_columns == RASTER_WIDE_TILE_COLS)), id);
}
