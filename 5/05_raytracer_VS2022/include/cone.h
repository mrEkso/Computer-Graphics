#ifndef CONE_H
#define CONE_H

#include "primitive.h"
#include <cmath>

class cone : public primitive {
public:
    cone(const tiny_vec<float, 3>& apex, float height, float radius);
    virtual std::pair<tiny_vec<float, 3>, tiny_vec<float, 3>> calc_bounds() override;
    virtual bool closest_intersection(intersection_info* hit, float min_lambda, primitive* dont_hit) override;
    virtual bool any_intersection(ray<float>& r, float min_lambda, float max_lambda, primitive* dont_hit) override;
protected:
    void calc_normal(intersection_info* hit, const tiny_vec<float, 3>& intersect_point) const;
private:
    tiny_vec<float, 3> apex;
    float height;
    float radius;
    float radius2; // radius squared for calculations
    tiny_vec<float, 3> base; // calculated as apex + height * direction (unit vector)
};

#endif // CONE_H
