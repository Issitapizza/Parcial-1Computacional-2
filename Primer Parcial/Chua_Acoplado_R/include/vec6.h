#pragma once
struct Vec6 {
    double x1, x2, x3, x4, x5, x6;
    Vec6() : x1(0),x2(0),x3(0),x4(0),x5(0),x6(0) {}
    Vec6(double a,double b,double c,double d,double e,double f)
        : x1(a),x2(b),x3(c),x4(d),x5(e),x6(f) {}

    Vec6 operator+(const Vec6& o) const { return {x1+o.x1,x2+o.x2,x3+o.x3,x4+o.x4,x5+o.x5,x6+o.x6}; }
    Vec6 operator-(const Vec6& o) const { return {x1-o.x1,x2-o.x2,x3-o.x3,x4-o.x4,x5-o.x5,x6-o.x6}; }
    Vec6 operator*(double s) const { return {x1*s,x2*s,x3*s,x4*s,x5*s,x6*s}; }
    Vec6& operator+=(const Vec6& o){ x1+=o.x1; x2+=o.x2; x3+=o.x3; x4+=o.x4; x5+=o.x5; x6+=o.x6; return *this; }
};

