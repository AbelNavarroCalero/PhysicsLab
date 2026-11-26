#include <cmath>
#include "math/Vec2.h"
#include <iostream>
using namespace std;

    Vec2::Vec2(double x, double y)
        : x(x), y(y)
        {
        }

    Vec2::Vec2()
        : x(0), y(0)
    {
    }

    Vec2 Vec2::operator+(const Vec2& v2){
    Vec2 suma;
    suma.x=x+v2.x;
    suma.y=y+v2.y;
    return suma;
    }

    Vec2 Vec2::operator-(const Vec2& v2){
    Vec2 resta;
    resta.x=x-v2.x;
    resta.y=y-v2.y;
    return resta;
    }

    double Vec2::ProdEscalar(const Vec2& v2) const{
    double suma;
    suma=(x*v2.x)+(y*v2.y);
    return suma;
    }

    double Vec2::Norma(){
    return sqrt((x*x)+(y*y));
    }

    Vec2 Vec2::operator*(double k){
        Vec2 v;
        v.x=x*k;
        v.y=y*k;
        return v;
    }

    Vec2 Vec2::operator/(double k){
        Vec2 v;
        if(k!=0){
            v.x=x/k;
            v.y=y/k;
            return v;
        }
        else{
            v.x=0;
            v.y=0;
            cout << "No es posible dividir por 0" << endl;
            return v;
        }
    }
    
    Vec2 Vec2::Normaliza(){
        return operator/(Norma());
    }

    ostream& operator<<(ostream& os, const Vec2& v){
        os << "(" << v.x << ", " << v.y << ")";
        return os;
    }

      




