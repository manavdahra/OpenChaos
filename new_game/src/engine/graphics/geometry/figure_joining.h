#ifndef ENGINE_GRAPHICS_GEOMETRY_FIGURE_JOINING_H
#define ENGINE_GRAPHICS_GEOMETRY_FIGURE_JOINING_H

#include "engine/graphics/graphics_engine/game_graphics_engine.h"

#include <vector>

// Enhanced characters: joins the two pieces of an arm or leg at the elbow and the
// knee. In the original models they often do not meet (a gap at the elbow) or both
// taper off (a pinched knee).
//
// Person rigs only (15 body parts, see body_part_parent[]). Call order per mesh
// build, in bind space: figure_join_limbs, figure_round_model, the joint blending,
// figure_match_joined_weights.

// True for the two pieces of one arm or leg: upper arm + forearm, thigh + shin.
bool figure_is_limb_pair(int part_a, int part_b);

// Moves matching points of the two end rings to the same place. A joint whose
// rings do not match (boot tops, short sleeves) is left alone.
void figure_join_limbs(std::vector<GESkinVertex>& verts, const GEMatrix* bind_world);

// Gives joined points of the two pieces the same bone weights, so that they move
// together in every pose.
void figure_match_joined_weights(std::vector<GESkinVertex>& verts);

#endif // ENGINE_GRAPHICS_GEOMETRY_FIGURE_JOINING_H
