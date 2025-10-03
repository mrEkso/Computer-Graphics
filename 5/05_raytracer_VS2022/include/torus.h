#pragma once
#ifndef TORUS_H
#define TORUS_H

#include "primitive.h"
#include <vector>
#include <complex>
#include <limits>

class torus : public primitive {
    tiny_vec<float, 3> center;
    float major_radius, minor_radius;
    float major_radius2, minor_radius2;

public:
    torus(const tiny_vec<float, 3>& c, float R, float r);
    void set_radii(float R, float r);
    std::pair<tiny_vec<float, 3>, tiny_vec<float, 3>> calc_bounds() override;
    bool closest_intersection(intersection_info* hit, float min_lambda, primitive* dont_hit) override;
    bool any_intersection(ray<float>& r, float min_lambda, float max_lambda, primitive* dont_hit) override;
    void calc_normal(intersection_info* hit) const;
};

#endif // TORUS_H
