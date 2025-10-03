#pragma once
#include "tool_base.h"
#include <vector>
#include <cmath>
class bresenham_star_tool : public tool_base {
public:
    bresenham_star_tool(canvas_buffer& canvas, int points = 5, int radius = 5);

    virtual void draw(int x0, int y0, int x1, int y1) override;

    virtual void set_text(std::stringstream& stream) override;

    void set_num_points(int points);
    void set_radius(int radius);

    int get_num_points() const;
    int get_radius() const;

private:
    int num_points;  
    int radius;     

    void draw_star(int cx, int cy, int outer_radius, int num_points, double angleOffset);

    void draw_bresenham_line(int x0, int y0, int x1, int y1);
};
