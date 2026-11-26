#pragma once

#include "physics/Force.h"
#include "physics/Particle.h"


class UniformGravity : public Force{

    private:

    Vec3 g;

    public:

    UniformGravity(const Vec3& g);
    
    void Apply(PhysicsLab::physics::Particle& p, double time) const override;

};