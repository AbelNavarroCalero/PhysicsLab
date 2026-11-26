#pragma once

#include "integrators/Integrator.h"
#include "physics/Particle.h"



class EulerIntegrator : public Integrator{

    public:

    void Step(World& world, double dt) const override;
};