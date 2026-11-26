#pragma once

#include "math/Math.h"
#include "physics/Physics.h"

namespace PhysicsLab::physics{

    class UniversalGravity : public Interaction{

        private:

        double G=6.6743e-11;

        double softering = 1e-3;

        public:

        void gravity(double newG, double newsoftering);

        Vec3 CalculateForce(PhysicsLab::physics::Particle& p1, PhysicsLab::physics::Particle& p2) const;

        void Apply(std::vector<Particle>& particles, double time) const override;

        void SetG(double newG);

    };
}