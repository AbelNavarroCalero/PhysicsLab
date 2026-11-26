#pragma once

#include "integrators/Integrator.h"
#include "physics/Particle.h"

class Vec3;



class RK4Integrator : public Integrator{

    private:

    struct Derivative {
    Vec3 dx; 
    Vec3 dv; 
    };

    public:

    void Step(World& world, double dt) const override;
};