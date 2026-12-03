#include <iostream>
#include <cmath>
#include <iomanip>
#include <utility>
#include <windows.h>

//#include "cordic.hpp"
using namespace std;

// used double for better floating point accuracy
// since cos(pi) = -1
const double PI = acos(-1.0);

pair<double, double> cordic(double degree, int n) {
    // deg to radian
    double target = degree * PI / 180.0;

    // initial coord (1, 0)
    double x = 1.0;
    double y = 0.0;
    double z = target;

    // adjust vector size
    double K = 1.0;

    for (int i = 0; i < n; i++) {
        double angle = atan(pow(2.0, -i));

        // in cordic, we use angle of atan(2^-i) for faster calculation
        double t = pow(2.0, -i);

        
        int direction;

        // rotate left if we're smaller than the tharget
        if(z >= 0)
            direction = 1;
        // rotate right if we're bigger than the target
        else
            direction = -1;

        // update coordinate (pre calculated formula)
        double next_x = x - direction * t * y;
        double next_y = y + direction * t * x;

        x = next_x;
        y = next_y;

        // calculate direction left
        z -= direction * angle;

        // what we need to multiply to get vector with length of 1
        K /= sqrt(1.0 + t * t);
    }

    // normalize the vector to 1
    x *= K;
    y *= K;

    return {x, y};
}