#pragma once

#include "integrators/Integrator.h"
#include "physics/Particle.h"

class World;


class SympleticEulerIntegrator : public Integrator{

    public:

    void Step(World& world, double dt) const override;
};