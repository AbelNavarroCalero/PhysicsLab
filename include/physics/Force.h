#pragma once

#include "Physics/particle.h"

class Force{

    public:

    virtual void Apply(PhysicsLab::physics::Particle& p, double time) const=0;

    virtual ~Force()=default;
};