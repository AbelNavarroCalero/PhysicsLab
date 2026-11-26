#pragma once

#include <iostream>

class Vec3{

public:

    double x;
    double y;
    double z;

    Vec3(double x, double y, double z);

    Vec3();

    Vec3 operator+(const Vec3& v2);

    Vec3 operator-(const Vec3& v2);

    Vec3 operator*(double k) const;

    Vec3 operator/(double k);

    double ProdEscalar(const Vec3& v2);

    double Norma();

    Vec3 Normaliza();

    Vec3 ProdVectorial(const Vec3& v2);

    Vec3 operator-() const;

};

std::ostream& operator<<(std::ostream& os, const Vec3& v);
