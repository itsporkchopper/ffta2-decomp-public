#include "map_texture_animation.h"

void Map_ApplyTextureAnimationCoordinates(MapTextureAnimationRecord *animationRecord, u32 frameIndex, MapLayerQuadSection *quadSection)
{
    MapLayerQuad *quad;
    s32 textureWidth, textureHeight;
    MapTextureAnimationFrame *frame;
    if (animationRecord->quadIndex >= quadSection->quadCount) return;
    frame = &animationRecord->frames[frameIndex];
    quad = &quadSection->quads[animationRecord->quadIndex];
    textureWidth = quad->vertices[2].textureU - quad->vertices[0].textureU;
    textureHeight = quad->vertices[2].textureV - quad->vertices[0].textureV;
    quad->vertices[0].textureU = frame->u;
    quad->vertices[0].textureV = frame->v;
    quad->vertices[1].textureU = frame->u;
    quad->vertices[1].textureV = frame->v + textureHeight;
    quad->vertices[2].textureU = frame->u + textureWidth;
    quad->vertices[2].textureV = frame->v + textureHeight;
    quad->vertices[3].textureU = frame->u + textureWidth;
    quad->vertices[3].textureV = frame->v;
}
