#include "torus.h"


torus::torus(const tiny_vec<float, 3>& c, float R, float r) :
    center(c), major_radius(R), minor_radius(r) {
    major_radius2 = R * R;
    minor_radius2 = r * r;
}

void torus::set_radii(float R, float r) {
    major_radius = R;
    minor_radius = r;
    major_radius2 = R * R;
    minor_radius2 = r * r;
}

std::pair<tiny_vec<float, 3>, tiny_vec<float, 3>> torus::calc_bounds() {
    float total_radius = major_radius + minor_radius;
    tiny_vec<float, 3> minb = center - tiny_vec<float, 3>(total_radius, total_radius, minor_radius);
    tiny_vec<float, 3> maxb = center + tiny_vec<float, 3>(total_radius, total_radius, minor_radius);
    return std::make_pair(minb, maxb);
}

// Helper function to solve a cubic equation using Cardano's method
static std::vector<std::complex<float>> solve_cubic(float a, float b, float c, float d) {
    std::vector<std::complex<float>> roots;

    float delta0 = b * b - 3 * a * c;
    float delta1 = 2 * b * b * b - 9 * a * b * c + 27 * a * a * d;
    std::complex<float> delta1_sq = delta1 * delta1 - 4.0f * delta0 * delta0 * delta0;
    std::complex<float> C = std::pow((delta1 + std::sqrt(delta1_sq)) / 2.0f, 1.0f / 3.0f);

    if (C == std::complex<float>(0.0f, 0.0f))
        C = std::complex<float>(1e-6f, 0.0f); // A small number to avoid division by zero

    std::complex<float> omega1(-0.5f, std::sqrt(3.0f) / 2.0f);
    std::complex<float> omega2(-0.5f, -std::sqrt(3.0f) / 2.0f);

    for (int k = 0; k < 3; ++k) {
        std::complex<float> omega_k = (k == 0) ? std::complex<float>(1.0f, 0.0f) : (k == 1 ? omega1 : omega2);
        std::complex<float> temp = omega_k * C;
        if (temp == std::complex<float>(0.0f, 0.0f))
            temp = std::complex<float>(1e-6f, 0.0f); // Adjusted to avoid division by zero
        std::complex<float> root = -1.0f / (3.0f * a) * (b + temp + delta0 / temp);
        roots.push_back(root);
    }

    return roots;
}

// Helper function to solve a quartic equation using Ferrari's method
static std::vector<std::complex<float>> solve_quartic(float a, float b, float c, float d, float e) {
    std::vector<std::complex<float>> roots;

    // Reduce the quartic equation to a depressed quartic
    float alpha = -3.0f * b * b / (8.0f * a * a) + c / a;
    float beta = b * b * b / (8.0f * a * a * a) - b * c / (2.0f * a * a) + d / a;
    float gamma = -3.0f * b * b * b * b / (256.0f * a * a * a * a) + b * b * c / (16.0f * a * a * a) - b * d / (4.0f * a * a) + e / a;

    // Solve the resolvent cubic
    std::vector<std::complex<float>> cubic_roots = solve_cubic(1.0f, alpha / 2.0f, (alpha * alpha - 4.0f * gamma) / 16.0f, -beta * beta / 64.0f);
    std::complex<float> y = cubic_roots[0]; // Take the first root of the cubic

    std::complex<float> R = std::sqrt(0.25f * alpha + y);
    std::complex<float> D1 = 2.0f * y - alpha;
    std::complex<float> D2 = std::sqrt(D1 - 4.0f * gamma);

    std::complex<float> E1 = std::sqrt(0.25f * (y * y - gamma) + 0.5f * beta / R);
    std::complex<float> E2 = std::sqrt(0.25f * (y * y - gamma) - 0.5f * beta / R);

    // Calculate the four roots of the quartic
    roots.push_back(-b / (4.0f * a) + 0.5f * (R + E1));
    roots.push_back(-b / (4.0f * a) + 0.5f * (R - E1));
    roots.push_back(-b / (4.0f * a) - 0.5f * (R + E2));
    roots.push_back(-b / (4.0f * a) - 0.5f * (R - E2));

    return roots;
}



bool torus::closest_intersection(intersection_info* hit, float min_lambda, primitive* dont_hit) {
    if (this == dont_hit) return false;

    ray<float> r = hit->get_incoming_ray();
    tiny_vec<float, 3> o = r.get_origin() - center;
    tiny_vec<float, 3> d = r.get_direction();

    // Compute necessary values
    float o_dot_d = dot(o, d);
    float o_dot_o = dot(o, o);
    float d_dot_d = dot(d, d);

    // Coefficients for the quartic equation
    float A = d_dot_d * d_dot_d;
    float B = 4 * d_dot_d * o_dot_d;
    float C = 2 * d_dot_d * (o_dot_o - major_radius2 - minor_radius2) + 4 * o_dot_d * o_dot_d + 4 * major_radius2 * d[2] * d[2];
    float D = 4 * (o_dot_o - major_radius2 - minor_radius2) * o_dot_d + 8 * major_radius2 * o[2] * d[2];
    float E = (o_dot_o - major_radius2 - minor_radius2) * (o_dot_o - major_radius2 - minor_radius2) - 4 * major_radius2 * (minor_radius2 - o[2] * o[2]);

    std::vector<std::complex<float>> complex_roots = solve_quartic(A, B, C, D, E);
    float closest_lambda = std::numeric_limits<float>::max();
    bool found = false;

    for (const auto& root : complex_roots) {
        if (std::abs(root.imag()) < 1e-6 && root.real() > min_lambda && root.real() < closest_lambda) {
            closest_lambda = root.real();
            found = true;
        }
    }

    if (found) {
        hit->set_lambda(closest_lambda);
        hit->set_object(this);
        return true;
    }
    return false;
}




bool torus::any_intersection(ray<float>& r, float min_lambda, float max_lambda, primitive* dont_hit) {
    if (this == dont_hit) return false;

    intersection_info hit;
    hit.set_incoming_ray(r);
    if (closest_intersection(&hit, min_lambda, dont_hit)) {
        float lambda = hit.get_lambda();
        return lambda >= min_lambda && lambda <= max_lambda;
    }
    return false;
}


void torus::calc_normal(intersection_info* hit) const {
    tiny_vec<float, 3> p = hit->get_location() - center;
    float pmag = std::sqrt(dot(p, p) - p[2] * p[2]); // magnitude of the projection of p onto the XY plane
    tiny_vec<float, 3> normal = p - tiny_vec<float, 3>(p[0], p[1], 0) * (major_radius / pmag);
    normal.normalize(); // Assuming normalization function correctly scales the vector to unit length
    hit->set_normal(normal);
}