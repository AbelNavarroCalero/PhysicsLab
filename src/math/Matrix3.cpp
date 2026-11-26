#include <iostream>
#include <cmath>
#include "math/Vec3.h"
#include "math/Mat3.h"
#include "math/Mat2.h"
#include <iomanip>

using namespace std;

Mat3::Mat3()
    : F1(), F2(), F3()
{
}

Mat3::Mat3(const Vec3& F1, const Vec3& F2, const Vec3& F3)
    : F1(F1), F2(F2), F3(F3)
{
}

Mat3 Mat3::operator+(const Mat3& B){
    return Mat3((F1 + B.F1), (F2 + B.F2), (F3 + B.F3));
}

Mat3 Mat3::operator-(const Mat3& B){
    return Mat3((F1 - B.F1), (F2 - B.F2), (F3 - B.F3));
}

Mat3 Mat3::operator*(const double& k){
    return Mat3((F1 * k), (F2 * k), (F3 * k));
}

Mat3 Mat3::operator/(const double& k){
    if(k != 0){
        return Mat3((F1 / k), (F2 / k), (F3 / k));
    }
    else{
        return Mat3();
    }
}

Mat3 Mat3::operator*(const Mat3& B){
    Vec3 C1(B.F1.x, B.F2.x, B.F3.x);
    Vec3 C2(B.F1.y, B.F2.y, B.F3.y);
    Vec3 C3(B.F1.z, B.F2.z, B.F3.z);

    return Mat3(
        Vec3(F1.ProdEscalar(C1), F1.ProdEscalar(C2), F1.ProdEscalar(C3)),
        Vec3(F2.ProdEscalar(C1), F2.ProdEscalar(C2), F2.ProdEscalar(C3)),
        Vec3(F3.ProdEscalar(C1), F3.ProdEscalar(C2), F3.ProdEscalar(C3))
    );
}

Vec3 Mat3::operator*(const Vec3& v){
    return Vec3(F1.ProdEscalar(v), F2.ProdEscalar(v), F3.ProdEscalar(v));
}

double Mat3::Det() const{
    return ((F1.x * F2.y * F3.z) +
            (F2.x * F3.y * F1.z) +
            (F1.y * F2.z * F3.x) -
            (F1.z * F2.y * F3.x) -
            (F1.x * F2.z * F3.y) -
            (F1.y * F2.x * F3.z));
}

Mat3 Mat3::TrasP() const{
    Vec3 C1(F1.x, F2.x, F3.x);
    Vec3 C2(F1.y, F2.y, F3.y);
    Vec3 C3(F1.z, F2.z, F3.z);
    return Mat3(C1, C2, C3);
}

Mat3 Mat3::Adj() const{
    Mat3 aux;

    aux.F1.x = (F2.y * F3.z - F2.z * F3.y);
    aux.F1.y = -(F2.x * F3.z - F2.z * F3.x);
    aux.F1.z = (F2.x * F3.y - F2.y * F3.x);

    aux.F2.x = -(F1.y * F3.z - F1.z * F3.y);
    aux.F2.y = (F1.x * F3.z - F1.z * F3.x);
    aux.F2.z = -(F1.x * F3.y - F1.y * F3.x);

    aux.F3.x = (F1.y * F2.z - F1.z * F2.y);
    aux.F3.y = -(F1.x * F2.z - F1.z * F2.x);
    aux.F3.z = (F1.x * F2.y - F1.y * F2.x);

    return aux.TrasP();
}

Mat3 Mat3::Inv() const{
    if(Det() != 0){
        return Mat3(Adj() / Det());
    }
    else{
        cout << "La matriz es singular, no se puede calcular su inversa" << endl;
        return Mat3();
    }
}

ostream& operator<<(ostream& os, const Mat3& B){

    os << "| " << setw(5) << B.F1.x << setw(7) << B.F1.y << setw(7) << B.F1.z << " |" << '\n'
       << "| " << setw(5) << B.F2.x << setw(7) << B.F2.y << setw(7) << B.F2.z << " |" << '\n'
       << "| " << setw(5) << B.F3.x << setw(7) << B.F3.y << setw(7) << B.F3.z << " |" << '\n';

    return os;
}