#pragma once

#include "math/Vec3.h"
#include <iostream>

class Mat3{

public:

    Vec3 F1;
    Vec3 F2;
    Vec3 F3;

    Mat3();

    Mat3(const Vec3& F1, const Vec3& F2, const Vec3& F3);

    Mat3 operator+(const Mat3& B);

    Mat3 operator-(const Mat3& B);

    Mat3 operator*(const double& k);

    Mat3 operator/(const double& k);

    Mat3 operator*(const Mat3& B);

    Vec3 operator*(const Vec3& v);

    double Det() const;

    Mat3 TrasP() const;

    Mat3 Adj() const;

    Mat3 Inv() const;

};

std::ostream& operator<<(std::ostream& os, const Mat3& B);