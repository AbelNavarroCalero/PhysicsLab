#include "integrators/RK4Integrator.h"
#include "physics/Physics.h"
#include "math/Math.h"
#include "simulations/World.h"
#include <vector>

using namespace PhysicsLab::physics;
using namespace std;


    void RK4Integrator::Step(World& world, double dt) const{
        auto& particles = world.GetParticles();

        size_t n = particles.size();
        vector<Derivative> k1(n), k2(n), k3(n), k4(n);
        vector<Vec3> x0(n), v0(n);

        for(size_t i=0; i<n; i++){
            x0[i]=particles[i].position;
            v0[i]=particles[i].velocity;
        }

        world.ComputeForces();

        for(size_t i=0; i<n; i++){
            k1[i].dx=particles[i].velocity;
            k1[i].dv=particles[i].force/particles[i].mass;

            particles[i].position = x0[i] + k1[i].dx*0.5*dt;
            particles[i].velocity = v0[i] + k1[i].dv*0.5*dt;
        }

        world.ComputeForces();

        for(size_t i=0; i<n; i++){

            k2[i].dx=particles[i].velocity;
            k2[i].dv=particles[i].force/particles[i].mass;

            particles[i].position = x0[i] + k2[i].dx*0.5*dt;
            particles[i].velocity = v0[i] + k2[i].dv*0.5*dt;
        }

        world.ComputeForces();

        for(size_t i=0; i<n; i++){

            k3[i].dx=particles[i].velocity;
            k3[i].dv=particles[i].force/particles[i].mass;

            particles[i].position = x0[i] + k3[i].dx*dt;
            particles[i].velocity = v0[i] + k3[i].dv*dt;
        }

        world.ComputeForces();
        
        for(size_t i=0; i<n; i++){

            k4[i].dx=particles[i].velocity;
            k4[i].dv=particles[i].force/particles[i].mass;

            particles[i].position=x0[i]+(k1[i].dx + k2[i].dx*2 + k3[i].dx*2 + k4[i].dx)*(dt/6.0);
            particles[i].velocity=v0[i]+(k1[i].dv + k2[i].dv*2 + k3[i].dv*2 + k4[i].dv)*(dt/6.0);

            
        }

    }
