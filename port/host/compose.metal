/* The shared ComposeFrame types and pixel operations precede this kernel. */
kernel void compose_picture(constant ComposeControl &control [[buffer(0)]],
                            device const ComposeFrame &frame [[buffer(1)]],
                            texture2d<uint, access::read> geometry [[texture(0)]],
                            texture2d<float, access::write> output [[texture(1)]],
                            uint2 id [[thread_position_in_grid]])
{
    uint2 ds = id / control.output_scale;
    if (ds.x >= COMPOSE_WIDTH || ds.y >= 2 * COMPOSE_HEIGHT)
        return;
    uint screen = ds.y / COMPOSE_HEIGHT, y = ds.y % COMPOSE_HEIGHT;
    uint engine = screen ^ ((control.power & 0x8000) ? 0 : 1);
    uint c = 0;
    if ((control.power & 1) && (control.power & (engine ? 0x200 : 2))) {
        ComposeLine line = frame.scanlines[engine][y];
        ComposePixel pixel = frame.pixels[engine][y][ds.x];
        if (control.raster_scale && line.three_d && line.display == COMPOSE_BGOBJ &&
            line.raster_serial == control.raster_serial) {
            uint x = (ds.x + line.three_d_scroll) & 511;
            uint raw = 0;
            if (x < COMPOSE_WIDTH) {
                uint2 subpixel = (id % control.output_scale) * control.raster_scale / control.output_scale;
                raw = geometry.read(uint2(x, y) * control.raster_scale + subpixel).r;
            }
            pixel.geometry = raw;
            pixel.layers01 = (pixel.layers01 & ~0x8000u) | ((raw >> 18) ? 0x8000u : 0);
        }
        c = compose_display(line, pixel);
    }
    uint3 rgb = uint3(c, c >> 6, c >> 12) & 63;
    output.write(float4(float3((rgb << 2) | (rgb >> 4)) / 255.0f, 1.0f), id);
}

kernel void compose_wide_picture(constant ComposeControl &control [[buffer(0)]],
                                 device const ComposeFrame &frame [[buffer(1)]],
                                 texture2d<uint, access::read> geometry [[texture(0)]],
                                 texture2d<float, access::write> output [[texture(1)]],
                                 uint2 id [[thread_position_in_grid]])
{
    uint width = output.get_width(), height = output.get_height();
    if (id.x >= width || id.y >= height)
        return;
    uint scale = control.output_scale;
    uint y = id.y / scale;
    int center = (int(width) - COMPOSE_WIDTH * int(scale)) / 2;
    int x = int(id.x) - center;
    bool inside = x >= 0 && x < COMPOSE_WIDTH * int(scale);
    ComposeLine line = frame.scanlines[0][y];
    ComposePixel pixel = inside ? frame.pixels[0][y][x / int(scale)] : ComposePixel{0, 0, 0, (1u << 24) | (1u << 29)};
    if (control.flags & COMPOSE_WIDE_3D_ONLY) /* the room under a one-screen view: 3D and backdrop only */
        pixel = ComposePixel{pixel.layers01 & 0xffffu, 0, pixel.geometry, (1u << 24) | (1u << 29)};
    if (line.three_d && line.display == COMPOSE_BGOBJ && line.raster_serial == control.raster_serial) {
        int scroll = (int(line.three_d_scroll + 256) & 511) - 256;
        int gx = int(id.x) + scroll * int(scale);
        uint raw = 0;
        if (gx >= 0 && gx < int(width))
            raw = geometry.read(uint2(gx, id.y)).r & 0x7fffff;
        pixel.geometry = raw;
        pixel.layers01 = (pixel.layers01 & ~0x8000u) | ((raw >> 18) ? 0x8000u : 0);
    }
    uint c = (control.power & 3) == 3 ? compose_display(line, pixel) : 0;
    uint3 rgb = uint3(c, c >> 6, c >> 12) & 63;
    output.write(float4(float3((rgb << 2) | (rgb >> 4)) / 255.0f, 1.0f), id);
}

vertex float4 present_vertex(uint vertex_id [[vertex_id]])
{
    const float2 corners[] = {float2(-1, 1), float2(3, 1), float2(-1, -3)};
    return float4(corners[vertex_id], 0, 1);
}

fragment float4 present_panel(float4 position [[position]],
                              constant uint4 *rectangles [[buffer(0)]],
                              texture2d<float> picture [[texture(0)]])
{
    uint4 source = rectangles[0], destination = rectangles[1];
    uint2 pixel = uint2(position.xy) - destination.xy;
    /* Each axis uses integer fractions of a source texel. The half-open
     * footprint ends at the panel boundary, even for a shared texture. */
    uint2 lower = pixel * source.zw;
    uint2 upper = lower + source.zw;
    uint2 first = lower / destination.zw;
    uint2 last = (upper - 1) / destination.zw;
    if (all(first == last))
        return picture.read(source.xy + first);

    float4 color = 0;
    for (uint y = first.y; y <= last.y; y++) {
        uint height = min(upper.y, (y + 1) * destination.w) - max(lower.y, y * destination.w);
        for (uint x = first.x; x <= last.x; x++) {
            uint width = min(upper.x, (x + 1) * destination.z) - max(lower.x, x * destination.z);
            color += picture.read(source.xy + uint2(x, y)) * float(width * height);
        }
    }
    return color / float(source.z * source.w);
}

/* The one-screen canvas (port/ui/canvas.h): premultiplied RGBA, blended over
 * the picture below. Whole-number scales read one texel; smaller windows
 * average the texels a pixel covers. */
fragment float4 present_canvas(float4 position [[position]],
                               constant uint4 *rectangles [[buffer(0)]],
                               texture2d<float> canvas [[texture(0)]])
{
    uint4 destination = rectangles[0];
    uint2 pixel = uint2(position.xy) - destination.xy;
    uint2 size = uint2(canvas.get_width(), canvas.get_height());
    if (destination.z >= size.x)
        return canvas.read(pixel * size / destination.zw);
    uint2 first = pixel * size / destination.zw, last = ((pixel + 1) * size - 1) / destination.zw;
    float4 sum = 0;
    for (uint y = first.y; y <= last.y; y++)
        for (uint x = first.x; x <= last.x; x++)
            sum += canvas.read(uint2(x, y));
    return sum / float((last.x - first.x + 1) * (last.y - first.y + 1));
}
