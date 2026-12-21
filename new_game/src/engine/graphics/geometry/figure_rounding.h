#ifndef ENGINE_GRAPHICS_GEOMETRY_FIGURE_ROUNDING_H
#define ENGINE_GRAPHICS_GEOMETRY_FIGURE_ROUNDING_H

#include "engine/graphics/graphics_engine/game_graphics_engine.h"

#include <cstdint>
#include <vector>

// Enhanced characters: rounds the angular original model. Every triangle is
// split into four and the new points are moved onto a smooth curve; the original
// corners move inwards a little, so the body keeps its size. Shoes stay as they are.
//
// Person rigs only (15 body parts, see body_part_parent[]). Call it once per mesh
// build, in bind space, before the joint blending: it expects single-bone vertices.
//
// ranges: (index_start, index_count) pairs per material, rewritten together with
// verts and inds. A model that would not fit 16-bit indices is left unchanged.
void figure_round_model(std::vector<GESkinVertex>& verts, std::vector<uint16_t>& inds,
    std::vector<uint32_t>& ranges, const GEMatrix* bind_world);

#endif // ENGINE_GRAPHICS_GEOMETRY_FIGURE_ROUNDING_H
