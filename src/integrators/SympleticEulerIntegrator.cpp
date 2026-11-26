#include "integrators/SympleticEulerIntegrator.h"
#include "physics/Physics.h"
#include "math/Math.h"
#include "simulations/World.h"

using namespace PhysicsLab::physics;


    void SympleticEulerIntegrator::Step(World& world, double dt) const{
        
        world.ComputeForces();
        for(Particle& p : world.GetParticles()){
            Vec3 a=p.force/p.mass;

            p.velocity=p.velocity+a*dt;
            p.position=p.position+p.velocity*dt;
        }
    }