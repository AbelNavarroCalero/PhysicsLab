#include "physics/Physics.h"
#include <vector>


using namespace std;
using namespace PhysicsLab::physics;



    double Energy::CalculateMecanicEnergy(World& world){

        auto& particles = world.GetParticles();

        double E;

        for(size_t i=0; i<particles.size(); i++){

            double v = particles[i];
            E=v*v*(0.5)*p[i].mass + p[i].mass*p[i+1].mass*G/r
        }
    }