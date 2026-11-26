#pragma once

#include "physics/Physics.h"

class World;

class Integrator{
    
    public:

    virtual void Step(World& world, double dt) const=0;

    virtual ~Integrator() = default;
};