#include "simulations/World.h"
#include "analysis/DataRecorder.h"

using namespace std;
using namespace PhysicsLab::physics;


    World::World()
        : time(0)
        {
        }

    void World::AddParticle(const Particle& p){
        particles.push_back(p);
    }

    void World::AddForce(Force* f){
        forces.push_back(f);
    }

    void World::SetIntegrator(const Integrator& i){
        integrator=&i;
    }

    void World::ComputeForces(){
        for(Particle& p : particles){
            p.ClearForce();
        }
        for(Force* f : forces){
            for(Particle& p : particles){
                f->Apply(p, time);
            }
        }
        for(Interaction* interaction : interactions){
            interaction->Apply(particles, time);
        }
    }

    void World::Step(double dt){
        if(!integrator){
            return;
        }

        integrator->Step(*this, dt);
        time+=dt;
    }

    void World::Clear(){
        particles.clear();
        forces.clear();
        integrator= nullptr;
        time=0;
    }

    void World::AddInteraction(Interaction* interaction){
        interactions.push_back(interaction);
    }

    const Particle& World::GetParticle(size_t i) const{
        return particles[i];
    }

    double World::GetTime() const{
        return time;
    }

    const std::vector<Particle>& World::GetParticles() const{
        return particles;
    }

    std::vector<Particle>& World::GetParticles(){
        return particles;
    }

    void World::ClearParticles(){
        particles.clear();
        time = 0.0;
    }

    