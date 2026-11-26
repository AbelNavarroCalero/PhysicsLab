#include <iostream>
#include <cmath>
#include "math/Vec3.h"
using namespace std;


    Vec3::Vec3(double x, double y, double z)
        : x(x), y(y), z(z)
    {
    }

    Vec3::Vec3()
        : x(0), y(0), z(0)
    {
    }

    Vec3 Vec3::operator+(const Vec3& v2){
        Vec3 aux;
        aux.x= x+v2.x;
        aux.y= y+v2.y;
        aux.z= z+v2.z;

        return aux;
    }

    Vec3 Vec3::operator-(const Vec3& v2){
        Vec3 aux;
        aux.x= x-v2.x;
        aux.y= y-v2.y;
        aux.z= z-v2.z;

        return aux;
    }

    Vec3 Vec3::operator*(double k) const{
        Vec3 aux;
        aux.x= x*k;
        aux.y= y*k;
        aux.z= z*k;

        return aux;
    }

    Vec3 Vec3::operator/(double k){
        Vec3 aux;
        if(k!=0){
            aux.x= x/k;
            aux.y= y/k;
            aux.z= z/k;
        }
        else{
            cout << "No se puede dividir por 0" << endl;
        }

        return aux;
    }

    double Vec3::ProdEscalar(const Vec3& v2){
        return ((x*v2.x)+(y*v2.y)+(z*v2.z));
    }

    double Vec3::Norma(){
        return sqrt(ProdEscalar(*this));
    }

    Vec3 Vec3::Normaliza(){
        return *this/Norma();
    }

    Vec3 Vec3::ProdVectorial(const Vec3& v2){
        Vec3 aux;
        aux.x= (y*v2.z)-(z*v2.y);
        aux.y= (z*v2.x)-(x*v2.z);
        aux.z= (x*v2.y)-(y*v2.x);
        return aux;
    }

    ostream& operator<<(ostream& os, const Vec3& v){
        os << "(" << v.x << ", " << v.y << ", " << v.z << ")";
        return os;
    }

    Vec3 Vec3::operator-() const {

        return Vec3(-x, -y, -z);

    }