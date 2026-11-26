#include <iostream>
#include <math.h>
#include "math/Mat2.h"
#include "math/Vec2.h"
#include <iomanip>

using namespace std;

Mat2::Mat2(const Vec2& v1, const Vec2& v2)
    : F1(v1), F2(v2)
{
}

Mat2::Mat2()
    : F1(), F2()
{
}

Mat2 Mat2::operator+(const Mat2& M2){
    return Mat2(F1 + M2.F1, F2 + M2.F2);
}

Mat2 Mat2::operator-(const Mat2& M2){
    return Mat2(F1 - M2.F1, F2 - M2.F2);
}

Mat2 Mat2::operator*(double k){
    return Mat2(F1 * k, F2 * k);
}

Mat2 Mat2::operator/(double k){
    return Mat2(F1 / k, F2 / k);
}

Mat2 Mat2::operator*(const Mat2& M2){
    Mat2 aux;

    Vec2 C1(M2.F1.x, M2.F2.x);
    Vec2 C2(M2.F1.y, M2.F2.y);

    aux.F1.x = F1.ProdEscalar(C1);
    aux.F1.y = F1.ProdEscalar(C2);
    aux.F2.x = F2.ProdEscalar(C1);
    aux.F2.y = F2.ProdEscalar(C2);

    return aux;
}

double Mat2::Det() const{
    return (F1.x * F2.y - F1.y * F2.x);
}

Vec2 Mat2::operator*(const Vec2& v2) const{
    return Vec2(F1.ProdEscalar(v2), F2.ProdEscalar(v2));
}

ostream& operator<<(ostream& os, const Mat2& M){

    os << fixed << setprecision(2);

    os << "| " << setw(5) << M.F1.x << setw(10) << M.F1.y << " |" << endl
       << "| " << setw(5) << M.F2.x << setw(10) << M.F2.y << " |" << endl;

    return os;
}