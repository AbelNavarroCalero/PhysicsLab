#include "physics/UniformGravity.h"
#include "physics/Particle.h"
#include "math/Math.h"
using namespace PhysicsLab::physics;

using namespace std;


    UniformGravity::UniformGravity(const Vec3& g)
        : g(g)
    {
    }
    

    void UniformGravity::Apply(Particle& p, double time) const{
        p.AddForce(g*p.mass);
    }