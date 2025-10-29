#pragma once
#include <cmath>
#include "vec3.h"

struct ChuaParams {
    // Elementos pasivos
    double C1;   // F
    double C2;   // F
    double L;    // H
    double R;    // Ohm

    // No linealidad (diodo de Chua)
    double m0;   // S (pendiente interna, más negativa)
    double m1;   // S (pendiente externa, menos negativa)
    double Bp;   // V (breakpoint)

    // Derivada (campo vectorial): y = (v1, v2, iL)
    Vec3 deriv(double t, const Vec3& y) const {
        (void)t; // no explícitamente dependiente de t
        double v1 = y.x, v2 = y.y, iL = y.z;

        auto g = [&](double v){
            return m1*v + 0.5*(m0 - m1)*( std::fabs(v + Bp) - std::fabs(v - Bp) );
        };

        double dv1 = ( (v2 - v1)/R - g(v1) ) / C1;
        double dv2 = ( (v1 - v2)/R + iL   ) / C2;
        double diL = ( -v2 ) / L;

        return Vec3{ dv1, dv2, diL };
    }
};
