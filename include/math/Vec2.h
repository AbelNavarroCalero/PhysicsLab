#pragma once

#include <iostream>

class Vec2{
public:

    double x;
    double y;

    Vec2(double x, double y);

    Vec2();

    Vec2 operator+(const Vec2& v2);

    Vec2 operator-(const Vec2& v2);

    double ProdEscalar(const Vec2& v2) const;

    double Norma();

    Vec2 operator*(double k);

    Vec2 operator/(double k);

    Vec2 Normaliza();

};

std::ostream& operator<<(std::ostream& os, const Vec2& v);

