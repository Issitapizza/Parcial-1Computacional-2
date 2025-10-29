#pragma once
#include "vec6.h"
#include <functional>

class RK4_6D {
public:
    static Vec6 step(const std::function<Vec6(double,const Vec6&)>& f,
                     double t, const Vec6& y, double h) {
        Vec6 k1 = f(t,y);
        Vec6 k2 = f(t+0.5*h, y + k1*(0.5*h));
        Vec6 k3 = f(t+0.5*h, y + k2*(0.5*h));
        Vec6 k4 = f(t+h, y + k3*h);
        return y + (k1 + k2*2.0 + k3*2.0 + k4)*(h/6.0);
    }
};

