#include "cone.h"

cone::cone(const tiny_vec<float, 3>& apex, float height, float radius)
    : apex(apex), height(height), radius(radius), radius2(radius* radius) {
    base = apex + tiny_vec<float, 3>(0, -height, 0); // assuming cone extends in the negative y-direction
}

std::pair<tiny_vec<float, 3>, tiny_vec<float, 3>> cone::calc_bounds() {
    // Calculate AABB bounding box
    tiny_vec<float, 3> minb = base;
    tiny_vec<float, 3> maxb = apex;
    maxb[0] += radius;
    maxb[2] += radius;
    minb[0] -= radius;
    minb[2] -= radius;
    return std::make_pair(minb, maxb);
}

bool cone::closest_intersection(intersection_info* hit, float min_lambda, primitive* dont_hit) {
    if (dont_hit == this) return false;
    ray<float> r = hit->get_incoming_ray();
    tiny_vec<float, 3> origin = r.get_origin() - apex;
    tiny_vec<float, 3> direction = r.get_direction();

    // Transform ray into the local space of the cone
    float tanTheta = radius / height;
    float tanTheta2 = tanTheta * tanTheta;

    // Ray-cone intersection formula
    float A = direction[0] * direction[0] + direction[2] * direction[2] - direction[1] * direction[1] * tanTheta2;
    float B = 2 * (origin[0] * direction[0] + origin[2] * direction[2] - origin[1] * direction[1] * tanTheta2);
    float C = origin[0] * origin[0] + origin[2] * origin[2] - origin[1] * origin[1] * tanTheta2;

    float discriminant = B * B - 4 * A * C;
    if (discriminant < 0) return false;

    float t0 = (-B - std::sqrt(discriminant)) / (2 * A);
    float t1 = (-B + std::sqrt(discriminant)) / (2 * A);
    if (t0 > t1) std::swap(t0, t1);

    float y0 = origin[1] + t0 * direction[1];
    float y1 = origin[1] + t1 * direction[1];

    // Check if intersections are within the bounds of the cone
    bool intersected = false;
    if (y0 <= 0 && y0 >= -height && t0 > min_lambda) {
        hit->set_lambda(t0);
        intersected = true;
    }
    else if (y1 <= 0 && y1 >= -height && t1 > min_lambda) {
        hit->set_lambda(t1);
        intersected = true;
    }

    if (intersected) {
        tiny_vec<float, 3> intersect_point = r.get_origin() + r.get_direction() * hit->get_lambda();
        calc_normal(hit, intersect_point);
        hit->set_object(this);
    }
    return intersected;
}

bool cone::any_intersection(ray<float>& r, float min_lambda, float max_lambda, primitive* dont_hit) {
    if (dont_hit == this) return false;
    tiny_vec<float, 3> origin = r.get_origin() - apex;
    tiny_vec<float, 3> direction = r.get_direction();

    float tanTheta = radius / height;
    float tanTheta2 = tanTheta * tanTheta;

    float A = direction[0] * direction[0] + direction[2] * direction[2] - direction[1] * direction[1] * tanTheta2;
    float B = 2 * (origin[0] * direction[0] + origin[2] * direction[2] - origin[1] * direction[1] * tanTheta2);
    float C = origin[0] * origin[0] + origin[2] * origin[2] - origin[1] * origin[1] * tanTheta2;

    float discriminant = B * B - 4 * A * C;
    if (discriminant < 0) return false;

    float t0 = (-B - std::sqrt(discriminant)) / (2 * A);
    float t1 = (-B + std::sqrt(discriminant)) / (2 * A);
    if (t0 > t1) std::swap(t0, t1);

    float y0 = origin[1] + t0 * direction[1];
    float y1 = origin[1] + t1 * direction[1];

    return (y0 <= 0 && y0 >= -height && t0 > min_lambda && t0 < max_lambda) ||
        (y1 <= 0 && y1 >= -height && t1 > min_lambda && t1 < max_lambda);
}

void cone::calc_normal(intersection_info* hit, const tiny_vec<float, 3>& intersect_point) const {
    // Compute the normal at the intersection point
    float norm_factor = sqrt(radius2 + height * height);
    tiny_vec<float, 3> normal = (intersect_point - base) + tiny_vec<float, 3>(0, height * (radius / norm_factor), 0);
    normal.normalize();
    hit->set_normal(normal);
}
