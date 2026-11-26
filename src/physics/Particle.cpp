#include <iostream>
#include "math/Math.h"
#include "physics/Particle.h"
#include <iomanip>

using namespace std;
namespace PhysicsLab::physics {

    Particle::Particle()
        : position(), velocity(), mass(0), force()
    {
    }

    Particle::Particle(const Vec3& position, const Vec3& velocity,
                       const double mass, const Vec3& force)
        : position(position), velocity(velocity), mass(mass), force(force)
    {
    }

    void Particle::ClearForce(){
        force = Vec3();
    }

    void Particle::AddForce(const Vec3& F){
        force = force + F;
    }

    ostream& operator<<(ostream& os, const Particle& p1){
        os << "Position: " << p1.position << '\n'
           << "Velocity: " << p1.velocity << '\n'
           << "Mass: " << p1.mass << '\n'
           << "Force: " << p1.force << '\n';

        return os;
    }

}