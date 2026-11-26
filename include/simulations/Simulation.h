#pragma once
#include "physics/Physics.h"
#include "simulations/World.h"
#include "analysis/DataRecorder.h"
#include <optional>

namespace PhysicsLab::simulation{

    class Simulation{

        private:
        World Mundo;
        double dt;
        double finaltime;
        PhysicsLab::analysis::DataRecorder recorder;

        public:

        Simulation(World& Mundo, double dt, double finaltime);

        void Run(bool DataRecord);

        void Step(bool DataRecord);

        const PhysicsLab::analysis::DataRecorder& GetRecorder() const;

        const PhysicsLab::physics::Particle& GetParticle(size_t i) const;

        const std::vector<PhysicsLab::physics::Particle>& GetParticles() const;

        const double GetTime() const;
    
    };
}
