#pragma once

#include <iostream>
#include "math/Vec2.h"

class Mat2{

public:

    Vec2 F1;
    Vec2 F2;

    Mat2(const Vec2& v1, const Vec2& v2);

    Mat2();

    Mat2 operator+(const Mat2& M2);

    Mat2 operator-(const Mat2& M2);

    Mat2 operator*(double k);

    Mat2 operator/(double k);

    Mat2 operator*(const Mat2& M2);

    double Det() const;

    Vec2 operator*(const Vec2& v2) const;

};

std::ostream& operator<<(std::ostream& os, const Mat2& M);