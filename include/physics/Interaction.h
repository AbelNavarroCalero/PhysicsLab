#pragma once

#include "physics/Physics.h"
#include <vector>

namespace PhysicsLab::physics {

    class Interaction{
        public:

        virtual void Apply(std::vector<PhysicsLab::physics::Particle>& particles, double time) const=0;

        virtual ~Interaction() = default;
    };

}