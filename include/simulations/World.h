#pragma once

#include "integrators/EulerIntegrator.h"
#include "math/Math.h"
#include "physics/Physics.h"
#include <vector>

class World{

    private:

    std::vector<PhysicsLab::physics::Particle> particles;
    std::vector<Force*> forces;
    const Integrator* integrator=nullptr;
    double time=0.0;
    std::vector<PhysicsLab::physics::Interaction*> interactions;

    public:

    World();

    void AddParticle(const PhysicsLab::physics::Particle& p);

    void AddForce(Force* f);

    void SetIntegrator(const Integrator& i);

    void ComputeForces();

    void Step(double dt);

    void Clear();

    void AddInteraction(PhysicsLab::physics::Interaction* interactions);

    const PhysicsLab::physics::Particle& GetParticle(size_t i) const;

    double GetTime() const;

    const std::vector<PhysicsLab::physics::Particle>& GetParticles() const;

    std::vector<PhysicsLab::physics::Particle>& GetParticles();

    void ClearParticles();
    

};