#include "engine/graphics/geometry/figure_rounding.h"

#include "engine/graphics/geometry/figure_joining.h"
#include "engine/graphics/geometry/figure_vec.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <map>
#include <tuple>
#include <utility>

using namespace figure_vec;

// Measurements and pictures behind the constants: tracker tasks 139 and
// 140 (12 people models).

namespace {

// Share of the bulge by which the original corners move inwards. Without it
// bodies swell: Darci's upper arm gains about 20% volume, with it 8%.
constexpr float SIZE_KEEP = 0.8f;
// An edge sharper than this is a real edge (collar, belt) and stays straight.
constexpr float SHARP_EDGE_DEG = 70.0f;
// Hair has sharper folds: with the limit above Darci's hair gets a notch on top.
constexpr float SHARP_EDGE_HEAD_DEG = 100.0f;
// Points of the head on an inward fold deeper than this stay where they are.
// Darci's hair has a step at the parting: rounding the hair on both sides of it
// uncovers the step, seen as a notch from behind.
constexpr float HEAD_FOLD_DEG = 70.0f;
// Upper limit of the bulge, as a share of the edge length.
constexpr float BULGE_MAX = 0.2f;
// Fully rounded hands look like balls.
constexpr float HAND_AMOUNT = 0.35f;
// A limb normal whose part across the bone is shorter than this (unit normal)
// belongs to the end cap: it says nothing about the roundness of the limb.
constexpr float MIN_ACROSS = 0.3f;
// An arm edge runs along the bone if the cosine of the angle between them is above
// this (45 degrees). The edges around the arm are close to 90 degrees.
constexpr float ALONG_ARM_COS = 0.7f;

// Sum of the unit face normals around a point below which the faces cancel out
// (two surfaces back to back): what is left is float noise, not a direction.
constexpr float MIN_NORMAL_SUM = 0.001f;

// Twice the area below which a triangle has no direction. The original points lie
// on whole units, so a real triangle is far larger; joined points leave empty ones.
constexpr float MIN_FACE_AREA_X2 = 0.01f;

constexpr float DEG_TO_RAD = 3.14159265f / 180.0f;

// Body part numbers of the person rig: body_part_parent[] in pose_composer.cpp.
constexpr int PART_HEAD = 11;

float part_amount(int part)
{
    switch (part) {
    case 3: // feet: rounding breaks the soles
    case 14:
        return 0.0f;
    case 7: // hands
    case 10:
        return HAND_AMOUNT;
    default:
        return 1.0f;
    }
}

// Limbs are tubes along the bone to the next part.
bool part_is_limb(int part)
{
    switch (part) {
    case 1: // left thigh, shin
    case 2:
    case 5: // left upper arm, forearm
    case 6:
    case 8: // right upper arm, forearm
    case 9:
    case 12: // right thigh, shin
    case 13:
        return true;
    default:
        return false;
    }
}

bool part_is_arm(int part)
{
    return part == 5 || part == 6 || part == 8 || part == 9; // upper arms, forearms
}

// Direction of the bone of a limb, to the next part down the limb.
Vec limb_axis(const GEMatrix* bind_world, int part)
{
    const GEMatrix& from = bind_world[part];
    const GEMatrix& to = bind_world[part + 1];
    return unit({ to._14 - from._14, to._24 - from._24, to._34 - from._34 });
}

struct Point {
    Vec pos;
    Vec normal;
    int part;
};

struct Edge {
    int a, b; // points
    int triangles = 0;
    Vec face[2] = {}; // unit normals of the first two triangles
    int far_point = -1; // corner of the second triangle that is not on the edge
    Vec bulge = { 0.0f, 0.0f, 0.0f };
    bool split = true; // gets a point in the middle
};

using Triangle = std::array<int, 3>;

Vec face_normal(const std::vector<Point>& points, const Triangle& t)
{
    const Vec& a = points[t[0]].pos;
    const Vec n = cross(points[t[1]].pos - a, points[t[2]].pos - a);
    return length(n) > MIN_FACE_AREA_X2 ? unit(n) : Vec { 0.0f, 0.0f, 0.0f };
}

// Same rule as the original normals: the average of the faces around a point.
void compute_normals(std::vector<Point>& points, const std::vector<Triangle>& tris)
{
    for (Point& p : points)
        p.normal = { 0.0f, 0.0f, 0.0f };
    for (const Triangle& t : tris) {
        const Vec n = face_normal(points, t);
        for (int p : t)
            points[p].normal = points[p].normal + n;
    }
    for (Point& p : points)
        p.normal = length(p.normal) > MIN_NORMAL_SUM ? unit(p.normal) : Vec { 0.0f, 0.0f, 0.0f };
}

} // namespace

void figure_round_model(std::vector<GESkinVertex>& verts, std::vector<uint16_t>& inds,
    std::vector<uint32_t>& ranges, const GEMatrix* bind_world)
{
    // At most one new vertex per triangle side.
    if (verts.size() + inds.size() > 0xFFFFu)
        return;

    // The model has separate vertices per material. Join those at the same place
    // of the same body part, otherwise cracks open along the material borders.
    std::vector<Point> points;
    std::vector<int> point_of(verts.size());
    std::map<std::tuple<int, float, float, float>, int> point_at;
    for (size_t i = 0; i < verts.size(); ++i) {
        const GESkinVertex& v = verts[i];
        const auto found = point_at.emplace(std::make_tuple((int)v.bones[0], v.x, v.y, v.z), (int)points.size());
        if (found.second)
            points.push_back({ { v.x, v.y, v.z }, {}, v.bones[0] });
        point_of[i] = found.first->second;
    }

    // The point of the neighbouring limb piece at exactly the same place, or -1.
    std::vector<int> mate(points.size(), -1);
    for (size_t p = 0; p < points.size(); ++p) {
        const Vec& pos = points[p].pos;
        const auto found = point_at.find(std::make_tuple(points[p].part + 1, pos.x, pos.y, pos.z));
        if (found != point_at.end() && figure_is_limb_pair(points[p].part, points[p].part + 1)) {
            mate[p] = found->second;
            mate[found->second] = (int)p;
        }
    }

    std::vector<Triangle> tris;
    tris.reserve(inds.size() / 3);
    for (size_t t = 0; t + 2 < inds.size(); t += 3)
        tris.push_back({ point_of[inds[t]], point_of[inds[t + 1]], point_of[inds[t + 2]] });
    compute_normals(points, tris);

    // Winding and the direction of the normals are not tied together: keep the side
    // the game uses.
    float side = 0.0f;
    for (size_t i = 0; i < verts.size(); ++i)
        side += dot(points[point_of[i]].normal, { verts[i].nx, verts[i].ny, verts[i].nz });
    const float normal_sign = side < 0.0f ? -1.0f : 1.0f;

    // Limbs: round only around the bone. The hidden caps at their ends tilt the
    // normals along the bone, which would blow the limb up into a barrel.
    for (Point& p : points) {
        if (!part_is_limb(p.part))
            continue;
        const Vec axis = limb_axis(bind_world, p.part);
        const Vec across = p.normal - axis * dot(p.normal, axis);
        p.normal = length(across) > MIN_ACROSS ? unit(across) : Vec { 0.0f, 0.0f, 0.0f };
    }

    std::vector<Edge> edges;
    std::map<std::pair<int, int>, int> edge_at;
    for (const Triangle& t : tris) {
        const Vec n = face_normal(points, t);
        for (int k = 0; k < 3; ++k) {
            const std::pair<int, int> key = std::minmax({ t[k], t[(k + 1) % 3] });
            const auto found = edge_at.emplace(key, (int)edges.size());
            if (found.second) {
                edges.emplace_back();
                edges.back().a = key.first;
                edges.back().b = key.second;
            }
            Edge& e = edges[found.first->second];
            if (e.triangles < 2)
                e.face[e.triangles] = n;
            if (e.triangles == 1)
                e.far_point = t[(k + 2) % 3];
            ++e.triangles;
        }
    }

    // On an inward fold the second triangle lies on the outer side of the first
    // one. Which side is the outer one: the face normals of the whole head point
    // away from its centre, or towards it, depending on the winding.
    Vec head_centre = { 0.0f, 0.0f, 0.0f };
    int head_points = 0;
    for (const Point& p : points) {
        if (p.part == PART_HEAD) {
            head_centre = head_centre + p.pos;
            ++head_points;
        }
    }
    head_centre = head_centre * (1.0f / (float)std::max(1, head_points));
    float outward = 0.0f;
    for (const Point& p : points) {
        if (p.part == PART_HEAD)
            outward += dot(p.normal, p.pos - head_centre);
    }
    const float cos_fold = cosf(HEAD_FOLD_DEG * DEG_TO_RAD);
    std::vector<bool> fixed(points.size(), false);
    for (const Edge& e : edges) {
        if (points[e.a].part != PART_HEAD || e.triangles != 2 || dot(e.face[0], e.face[1]) >= cos_fold)
            continue;
        const Vec to_far = points[e.far_point].pos - points[e.a].pos;
        if (dot(to_far, e.face[0]) * outward > 0.0f)
            fixed[e.a] = fixed[e.b] = true;
    }

    // Bulge of each edge: the middle of the cubic curve that leaves both ends at a
    // right angle to their normals (PN triangles, Vlachos et al. 2001). The 1/8 is
    // 3/8 (weight of an inner control point in the middle) * 1/3 (its distance).
    const float cos_sharp = cosf(SHARP_EDGE_DEG * DEG_TO_RAD);
    const float cos_sharp_head = cosf(SHARP_EDGE_HEAD_DEG * DEG_TO_RAD);
    std::vector<Vec> pull(points.size(), Vec { 0.0f, 0.0f, 0.0f });
    std::vector<int> pull_count(points.size(), 0);
    for (Edge& e : edges) {
        const Point& a = points[e.a];
        const Point& b = points[e.b];
        const float limit = a.part == PART_HEAD ? cos_sharp_head : cos_sharp;
        const bool sharp = e.triangles == 2 && dot(e.face[0], e.face[1]) <= limit;
        const Vec d = b.pos - a.pos;
        // Arms stay straight along the bone. A point halfway would bend them like a
        // bow: it bulges out, and it does not follow the elbow the way the ends do.
        if (part_is_arm(a.part))
            e.split = fabsf(dot(d, limb_axis(bind_world, a.part))) <= ALONG_ARM_COS * length(d);
        if (e.split && !sharp && !fixed[e.a] && !fixed[e.b]) {
            e.bulge = (b.normal * dot(d, b.normal) - a.normal * dot(d, a.normal)) * (part_amount(a.part) / 8.0f);
            const float len = length(e.bulge);
            const float len_max = BULGE_MAX * length(d);
            if (len > len_max)
                e.bulge = e.bulge * (len_max / len);
        }
        for (int p : { e.a, e.b }) {
            pull[p] = pull[p] + e.bulge;
            ++pull_count[p];
        }
    }

    const int corner_count = (int)points.size();
    for (int p = 0; p < corner_count; ++p) {
        if (pull_count[p] > 0)
            points[p].pos = points[p].pos - pull[p] * (SIZE_KEEP / (float)pull_count[p]);
    }
    // The middle of edge i becomes point corner_count + i (unused if it is not split).
    for (const Edge& e : edges)
        points.push_back({ (points[e.a].pos + points[e.b].pos) * 0.5f + e.bulge, {}, points[e.a].part });

    // Joined points of two limb pieces (figure_join_limbs) started at the same place
    // and were rounded with their own piece: bring them together again, and the
    // middles of the edges between them.
    const auto unite = [&](int p, int q) {
        points[p].pos = points[q].pos = (points[p].pos + points[q].pos) * 0.5f;
    };
    for (int p = 0; p < corner_count; ++p) {
        if (mate[p] > p)
            unite(p, mate[p]);
    }
    for (size_t i = 0; i < edges.size(); ++i) {
        const int a = mate[edges[i].a], b = mate[edges[i].b];
        if (a < 0 || b < 0)
            continue;
        const auto twin = edge_at.find(std::minmax({ a, b }));
        if (twin != edge_at.end() && twin->second > (int)i)
            unite(corner_count + (int)i, corner_count + twin->second);
    }

    // Split, material by material. Texture coordinates belong to vertices, not
    // points, so the new vertices are shared only inside one material.
    std::map<std::pair<int, int>, int> middle_at;
    const auto middle = [&](int i, int j) { // -1: this side stays whole
        const int edge = edge_at.at(std::minmax({ point_of[i], point_of[j] }));
        if (!edges[edge].split)
            return -1;
        const std::pair<int, int> key = std::minmax({ i, j });
        const auto found = middle_at.emplace(key, (int)verts.size());
        if (found.second) {
            GESkinVertex v = verts[i];
            v.u = (verts[i].u + verts[j].u) * 0.5f;
            v.v = (verts[i].v + verts[j].v) * 0.5f;
            verts.push_back(v);
            point_of.push_back(corner_count + edge);
        }
        return found.first->second;
    };
    std::vector<uint16_t> split;
    split.reserve(inds.size() * 4);
    const auto add = [&](int a, int b, int c) {
        for (int i : { a, b, c })
            split.push_back((uint16_t)i);
    };
    for (size_t m = 0; m + 1 < ranges.size(); m += 2) {
        const size_t begin = ranges[m], end = begin + ranges[m + 1];
        ranges[m] = (uint32_t)split.size();
        for (size_t t = begin; t + 2 < end; t += 3) {
            const int a = inds[t], b = inds[t + 1], c = inds[t + 2];
            if (part_amount(verts[a].bones[0]) == 0.0f) { // nothing to round, save the triangles
                add(a, b, c);
                continue;
            }
            const int ab = middle(a, b), bc = middle(b, c), ca = middle(c, a);
            if (ab >= 0 && bc >= 0 && ca >= 0) {
                add(a, ab, ca);
                add(ab, b, bc);
                add(ca, bc, c);
                add(ab, bc, ca);
                continue;
            }
            // Some sides stay whole: a fan from the last middle point. From a
            // corner it could contain an empty triangle along a split side.
            int outline[6];
            int count = 0, first = 0;
            const int corner_and_middle[3][2] = { { a, ab }, { b, bc }, { c, ca } };
            for (const auto& [corner, mid] : corner_and_middle) {
                outline[count++] = corner;
                if (mid >= 0) {
                    first = count;
                    outline[count++] = mid;
                }
            }
            for (int k = 1; k + 1 < count; ++k)
                add(outline[first], outline[(first + k) % count], outline[(first + k + 1) % count]);
        }
        ranges[m + 1] = (uint32_t)split.size() - ranges[m];
    }
    inds.swap(split);

    tris.clear();
    for (size_t t = 0; t + 2 < inds.size(); t += 3)
        tris.push_back({ point_of[inds[t]], point_of[inds[t + 1]], point_of[inds[t + 2]] });
    compute_normals(points, tris);
    for (size_t i = 0; i < verts.size(); ++i) {
        const Point& p = points[point_of[i]];
        verts[i].x = p.pos.x;
        verts[i].y = p.pos.y;
        verts[i].z = p.pos.z;
        if (length(p.normal) == 0.0f) // faces cancel out: keep the original normal
            continue;
        verts[i].nx = p.normal.x * normal_sign;
        verts[i].ny = p.normal.y * normal_sign;
        verts[i].nz = p.normal.z * normal_sign;
    }
}
