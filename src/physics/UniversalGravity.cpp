#include "physics/Physics.h"
#include "math/Math.h"

using namespace std;

using namespace PhysicsLab::physics;

    void UniversalGravity::gravity(double newG, double newsoftering){
        G=newG;
        softering=newsoftering;
    }

    Vec3 UniversalGravity::CalculateForce(Particle& p1, Particle& p2) const{
        Vec3 Fg;

        Vec3 relativeposition=(p1.position-p2.position);

        double r = relativeposition.Norma() + softering*softering;

        Fg=-(relativeposition*G*p1.mass*p2.mass)/(r*r*r);

        return Fg;
    }

    void UniversalGravity::Apply(vector<Particle>& particles, double time) const{
        
        for(size_t i = 0; i < particles.size(); i++){

            for(size_t j = i+1; j < particles.size(); j++){

                Vec3 Fg= CalculateForce(particles[i], particles[j]);

                particles[i].AddForce(Fg);
                particles[j].AddForce(-Fg);
            }

        }
    }

    void UniversalGravity::SetG(double newG){
        G = newG;
    }

