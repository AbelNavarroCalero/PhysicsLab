#include "integrators/VerletIntegrator.h"
#include "physics/Physics.h"
#include "math/Math.h"
#include "simulations/World.h"
#include <vector>

using namespace PhysicsLab::physics;
using namespace std;


    void VerletIntegrator::Step(World& world, double dt) const{

        auto& particles = world.GetParticles();

        Vec3 a;
        Vec3 Newa;

        vector<Vec3> oldAccelerations;
        oldAccelerations.reserve(particles.size());

        world.ComputeForces();
        
        for(Particle& p : particles){
            a=p.force/p.mass;
            oldAccelerations.push_back(a);
            p.position=p.position + p.velocity*dt + a*0.5*dt*dt;
        }

        world.ComputeForces();

        for(size_t i=0; i<particles.size(); i++){
            Newa=particles[i].force/particles[i].mass;
            particles[i].velocity=particles[i].velocity + (Newa+oldAccelerations[i])*0.5*dt;
        }
}
