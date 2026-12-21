#include "engine/graphics/geometry/figure_joining.h"

#include "engine/graphics/geometry/figure_vec.h"

#include <algorithm>
#include <array>
#include <cfloat>
#include <map>
#include <tuple>
#include <utility>

using namespace figure_vec;

// Measurements and pictures behind the constants: tracker task 140 (22 people models).
// A person is about 150 units tall.

namespace {

// The end ring of a piece lies within this distance of the joint, along the bone.
constexpr float RING_ZONE = 9.0f;
// Points closer to the middle than this share of the ring's radius are the tip of
// the end cap, not the ring.
constexpr float TIP_RADIUS = 0.5f;
// Matching points are at most this far apart across the bone. Clothes that really
// end at the joint (boot tops, short sleeves) are further apart: 3.7 and more.
constexpr float MATCH_MAX = 3.2f;
constexpr int RING_POINTS_MIN = 3;
// Limits the search over all assignments (6! = 720).
constexpr int RING_POINTS_MAX = 6;

// Body part numbers of the person rig: body_part_parent[] in pose_composer.cpp.
// The part above the joint is always the number before.
constexpr int LEFT_FOREARM = 6, RIGHT_FOREARM = 9, LEFT_SHIN = 2, RIGHT_SHIN = 13;

using Position = std::tuple<float, float, float>;
Position position_of(const GESkinVertex& v) { return { v.x, v.y, v.z }; }

Vec bone_origin(const GEMatrix* bind_world, int part)
{
    const GEMatrix& m = bind_world[part];
    return { m._14, m._24, m._34 };
}

std::vector<Vec> end_ring(const std::vector<GESkinVertex>& verts, int part, const Vec& joint, const Vec& axis)
{
    // The model has separate vertices per material: take each point once.
    std::vector<Vec> ring, across;
    for (const GESkinVertex& v : verts) {
        if (v.bones[0] != part)
            continue;
        const Vec pos = { v.x, v.y, v.z };
        const float along = dot(pos - joint, axis);
        if (fabsf(along) >= RING_ZONE)
            continue;
        const bool known = std::any_of(ring.begin(), ring.end(),
            [&](const Vec& p) { return p.x == pos.x && p.y == pos.y && p.z == pos.z; });
        if (known)
            continue;
        ring.push_back(pos);
        across.push_back(pos - joint - axis * along);
    }
    if (ring.empty())
        return ring;

    Vec lo = across[0], hi = across[0];
    for (const Vec& p : across) {
        lo = { std::min(lo.x, p.x), std::min(lo.y, p.y), std::min(lo.z, p.z) };
        hi = { std::max(hi.x, p.x), std::max(hi.y, p.y), std::max(hi.z, p.z) };
    }
    const Vec middle = (lo + hi) * 0.5f;
    float radius = 0.0f;
    for (const Vec& p : across)
        radius = std::max(radius, length(p - middle));
    std::vector<Vec> result;
    for (size_t i = 0; i < ring.size(); ++i) {
        if (length(across[i] - middle) > TIP_RADIUS * radius)
            result.push_back(ring[i]);
    }
    return result;
}

using PointPairs = std::vector<std::pair<Vec, Vec>>; // upper piece, lower piece

// Matching ring points at the joint above part `lower`; empty if the rings do not match.
PointPairs match_rings(const std::vector<GESkinVertex>& verts, const GEMatrix* bind_world, int lower)
{
    const Vec joint = bone_origin(bind_world, lower);
    const Vec upper_axis = unit(joint - bone_origin(bind_world, lower - 1));
    const Vec lower_axis = unit(bone_origin(bind_world, lower + 1) - joint);
    const Vec axis = unit(upper_axis + lower_axis);

    std::vector<Vec> few = end_ring(verts, lower - 1, joint, upper_axis);
    std::vector<Vec> many = end_ring(verts, lower, joint, lower_axis);
    const bool swapped = few.size() > many.size();
    if (swapped)
        few.swap(many);
    const int n = (int)few.size();
    const int m = (int)many.size();
    if (n < RING_POINTS_MIN || m > RING_POINTS_MAX || m - n > 1)
        return {};

    const auto dist_sq = [&](int i, int j) {
        const Vec d = few[i] - many[j];
        const Vec sideways = d - axis * dot(d, axis);
        return dot(sideways, sideways);
    };
    std::array<int, RING_POINTS_MAX> order, best = {};
    for (int j = 0; j < RING_POINTS_MAX; ++j)
        order[j] = j;
    float best_sum = FLT_MAX;
    do {
        float sum = 0.0f;
        for (int i = 0; i < n; ++i)
            sum += dist_sq(i, order[i]);
        if (sum < best_sum) {
            best_sum = sum;
            best = order;
        }
    } while (std::next_permutation(order.begin(), order.begin() + m));

    PointPairs pairs;
    for (int i = 0; i < n; ++i) {
        if (dist_sq(i, best[i]) >= MATCH_MAX * MATCH_MAX)
            return {};
        if (swapped)
            pairs.push_back({ many[best[i]], few[i] });
        else
            pairs.push_back({ few[i], many[best[i]] });
    }
    return pairs;
}

void move_point(std::vector<GESkinVertex>& verts, int part, const Vec& from, const Vec& to)
{
    for (GESkinVertex& v : verts) {
        if (v.bones[0] == part && v.x == from.x && v.y == from.y && v.z == from.z) {
            v.x = to.x;
            v.y = to.y;
            v.z = to.z;
        }
    }
}

} // namespace

bool figure_is_limb_pair(int part_a, int part_b)
{
    const int lower = std::max(part_a, part_b);
    return lower - std::min(part_a, part_b) == 1
        && (lower == LEFT_FOREARM || lower == RIGHT_FOREARM || lower == LEFT_SHIN || lower == RIGHT_SHIN);
}

void figure_join_limbs(std::vector<GESkinVertex>& verts, const GEMatrix* bind_world)
{
    constexpr int SIDES[][2] = { { LEFT_FOREARM, RIGHT_FOREARM }, { LEFT_SHIN, RIGHT_SHIN } };
    for (const auto& sides : SIDES) {
        const PointPairs left = match_rings(verts, bind_world, sides[0]);
        const PointPairs right = match_rings(verts, bind_world, sides[1]);
        if (left.empty() || right.empty()) // both sides look alike or none
            continue;
        for (int s = 0; s < 2; ++s) {
            for (const auto& pair : s == 0 ? left : right) {
                const Vec middle = (pair.first + pair.second) * 0.5f;
                move_point(verts, sides[s] - 1, pair.first, middle);
                move_point(verts, sides[s], pair.second, middle);
            }
        }
    }
}

void figure_match_joined_weights(std::vector<GESkinVertex>& verts)
{
    constexpr int INFLUENCES = 4; // GESkinVertex::bones[]
    constexpr int WEIGHT_SUM = 255;

    std::map<Position, std::vector<size_t>> at;
    for (size_t i = 0; i < verts.size(); ++i)
        at[position_of(verts[i])].push_back(i);

    for (const auto& entry : at) {
        const std::vector<size_t>& group = entry.second;
        const GESkinVertex& a = verts[group[0]];
        const auto other = std::find_if(group.begin(), group.end(),
            [&](size_t i) { return figure_is_limb_pair(a.bones[0], verts[i].bones[0]); });
        if (other == group.end())
            continue;
        const GESkinVertex& b = verts[*other];
        const int part_a = a.bones[0], part_b = b.bones[0];

        // Sum of both, per bone; the two own bones first, they must keep a slot.
        std::map<int, int> sum;
        for (const GESkinVertex* v : { &a, &b }) {
            for (int k = 0; k < INFLUENCES; ++k) {
                if (v->weights[k] > 0)
                    sum[v->bones[k]] += v->weights[k];
            }
        }
        std::vector<std::pair<int, int>> list(sum.begin(), sum.end()); // bone, weight
        const auto own = [&](int bone) { return bone == part_a || bone == part_b; };
        std::stable_sort(list.begin(), list.end(), [&](const auto& p, const auto& q) {
            return own(p.first) != own(q.first) ? own(p.first) : p.second > q.second;
        });
        if (list.size() > INFLUENCES)
            list.resize(INFLUENCES);
        int total = 0;
        for (const auto& p : list)
            total += p.second;
        int rest = WEIGHT_SUM;
        for (size_t k = 1; k < list.size(); ++k) {
            list[k].second = list[k].second * WEIGHT_SUM / total;
            rest -= list[k].second;
        }
        list[0].second = rest; // the weights add up to exactly 255

        for (size_t i : group) {
            GESkinVertex& v = verts[i];
            const int part = v.bones[0];
            if (part != part_a && part != part_b)
                continue;
            // Slot 0 stays the own bone: it tells which piece the vertex belongs to.
            std::vector<std::pair<int, int>> slots = list;
            const auto mine = std::find_if(slots.begin(), slots.end(), [&](const auto& p) { return p.first == part; });
            if (mine != slots.end())
                std::iter_swap(slots.begin(), mine);
            for (size_t k = 0; k < INFLUENCES; ++k) {
                v.bones[k] = k < slots.size() ? (uint8_t)slots[k].first : 0;
                v.weights[k] = k < slots.size() ? (uint8_t)slots[k].second : 0;
            }
        }
    }
}
