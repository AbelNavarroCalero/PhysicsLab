#include "physics/Physics.h"
#include <cmath>
#include <numbers>
#include <iostream>

using namespace PhysicsLab::physics;


    LaunchForce::LaunchForce(double F, double angle, double duration)
        : F(F), duration(duration)
        {
            SetAngle(angle);
        }

    void LaunchForce::Apply(Particle& p, double time) const{
        if(time<duration){
            p.AddForce(force);
        }
    }

    void LaunchForce::SetAngle(double newangle){
        angle=newangle;

        double rad = angle * std::numbers::pi / 180;

        force = Vec3(F * std::cos(rad), F * std::sin(rad), 0.0);
    }
