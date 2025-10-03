#include "bresenham_star_tool.h"
#include <cmath> // For sin and cos

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

bresenham_star_tool::bresenham_star_tool(canvas_buffer& canvas, int points, int radius)
    : tool_base(canvas), num_points(points), radius(radius) {
    shape = TS_STAR; // Setting the tool type as a star
}

void bresenham_star_tool::draw(int x0, int y0, int x1, int y1) {
    double angleOffset = atan2(y1 - y0, x1 - x0);

    int fixedRadius = this->radius; 

    draw_star(x0, y0, fixedRadius, num_points, angleOffset);
}

void bresenham_star_tool::draw_star(int cx, int cy, int outer_radius, int num_points, double angleOffset) {
    std::vector<std::pair<int, int>> vertices;
    double step = 2 * M_PI / num_points;
    for (int i = 0; i < 2 * num_points; ++i) {
        double angle = i * step / 2 + angleOffset; 
        int r = (i % 2 == 0) ? outer_radius : outer_radius / 2;
        int x = static_cast<int>(cx + r * std::cos(angle));
        int y = static_cast<int>(cy + r * std::sin(angle));
        vertices.push_back({ x, y });
    }

    for (size_t i = 0; i < vertices.size(); i++) {
        int next_index = (i + 1) % vertices.size();
        draw_bresenham_line(vertices[i].first, vertices[i].second, vertices[next_index].first, vertices[next_index].second);
    }
}

void bresenham_star_tool::draw_bresenham_line(int x0, int y0, int x1, int y1) {
    bool steep = std::abs(y1 - y0) > std::abs(x1 - x0);
    if (steep) {
        std::swap(x0, y0);
        std::swap(x1, y1);
    }
    if (x0 > x1) {
        std::swap(x0, x1);
        std::swap(y0, y1);
    }
    int dx = x1 - x0;
    int dy = std::abs(y1 - y0);
    int error = dx / 2;
    int ystep = (y0 < y1) ? 1 : -1;
    int y = y0;
    for (int x = x0; x <= x1; x++) {
        if (steep) {
            canvas.set_pixel(y, x); // Modify if using a different method
        }
        else {
            canvas.set_pixel(x, y);
        }
        error -= dy;
        if (error < 0) {
            y += ystep;
            error += dx;
        }
    }
}

void bresenham_star_tool::set_text(std::stringstream& stream) {
    stream << "Tool: Bresenham-Star (click and drag mouse to define outer radius, modify inner radius and points via settings)";
}

void bresenham_star_tool::set_num_points(int points) {
    num_points = points;
}

void bresenham_star_tool::set_radius(int radius) {
    this->radius = radius;
}

int bresenham_star_tool::get_num_points() const {
	return num_points;
}

int bresenham_star_tool::get_radius() const {
	return radius;
}