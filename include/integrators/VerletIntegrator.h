#pragma once

#include "integrators/Integrator.h"
#include "physics/Particle.h"

class World;


class VerletIntegrator : public Integrator{

    public:

    void Step(World& world, double dt) const override;
};