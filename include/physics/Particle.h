#pragma once

#include <iostream>
#include "math/Vec3.h"

namespace PhysicsLab::physics{

class Particle{

    public:

    Vec3 position;
    Vec3 velocity;
    Vec3 force;

    double mass;

    Particle();

    Particle(const Vec3& position, const Vec3& velocity, const double mass, const Vec3& force=Vec3());

    void ClearForce();

    void AddForce(const Vec3& F);

};

    std::ostream& operator<<(std::ostream& os, const Particle& p1);

}