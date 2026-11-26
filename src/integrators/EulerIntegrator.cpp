#include "integrators/EulerIntegrator.h"
#include "physics/Physics.h"
#include "math/Math.h"
#include "simulations/World.h"

using namespace PhysicsLab::physics;


    void EulerIntegrator::Step(World& world, double dt) const{
        for(Particle& p : world.GetParticles()){
            Vec3 a=p.force/p.mass;

            p.position=p.position+p.velocity*dt;
            p.velocity=p.velocity+a*dt;
            world.ComputeForces();
        }
    }