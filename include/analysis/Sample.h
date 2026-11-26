#pragma once

#include "physics/Physics.h"
#include <vector>

namespace PhysicsLab::analysis{

    struct Sample{

        double time;
        std::vector<PhysicsLab::physics::Particle> particles;
    };
}