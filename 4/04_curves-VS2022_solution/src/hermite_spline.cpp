//
// This source code is property of the Computer Graphics and Visualization 
// chair of the TU Dresden. Do not distribute in modified or unmodified form! 
// Copyright (C) 2016 CGV TU Dresden - All Rights Reserved
//
#include "hermite_spline.h"
#include <math.h>


// Initialize the curve and store a reference of the control points
hermite_spline::hermite_spline(std::vector<point2d>& control_points): abstract_curve(control_points)
{

}




// Evaluate the curve at "t"
point2d hermite_spline::evaluate(double t)
{
	int n = control_points.size() - 1;
	if (n < 1) return point2d(0.0, 0.0);

	int segment = std::min(int(t * n), n - 1);
	double local_t = (t * n) - segment;

	point2d& p0 = control_points[segment];
	point2d& p1 = control_points[segment + 1];
	point2d m0 = (segment > 0 ? (p1 - control_points[segment - 1]) / 2 : (p1 - p0));
	point2d m1 = (segment < n - 1 ? (control_points[segment + 2] - p0) / 2 : (p1 - p0));

	return p0 * evaluate_basis(0, local_t) +
		m0 * evaluate_basis(1, local_t) +
		p1 * evaluate_basis(2, local_t) +
		m1 * evaluate_basis(3, local_t);
}




// Evaluate a basis as a function of the control point "point_num"
// (counted from zero) and the domain parameter t
double hermite_spline::evaluate_basis(int point_num, double t)
{
	switch (point_num) {
	case 0: return (2 * t * t * t - 3 * t * t + 1);
	case 1: return (t * t * t - 2 * t * t + t);
	case 2: return (-2 * t * t * t + 3 * t * t);
	case 3: return (t * t * t - t * t);
	default: return 0;
	}
}


// Set debug text
void hermite_spline::set_text(std::stringstream &stream)
{
	stream<<"Type: Hermite (simple)";
}