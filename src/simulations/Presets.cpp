#include "simulations/Presets.h"
#include "math/Math.h"
#include "physics/Physics.h"
#include <vector>

namespace PhysicsLab::simulation {

using namespace PhysicsLab::physics;
using namespace PhysicsLab::simulation;
using namespace std;

vector<ScenarioPreset> Presets::GetDefaultScenarios(){
    vector<ScenarioPreset> lists;

    // 1. Coreografía en "8" de 3 cuerpos (Moore / Chenciner-Montgomery)
    lists.push_back({"Coreografia en 8", "3 masas iguales en orbita periodica caotica", 1.0, 1e-4, 1.0/120.0, 2,55.0f, {520.0f, 360.0f},
        {
            Particle(Vec3(-3.880,  0.972, 0.0), Vec3( 2.331,  2.162, 0.0), 100.0),
            Particle(Vec3( 3.880, -0.972, 0.0), Vec3( 2.331,  2.162, 0.0), 100.0),
            Particle(Vec3( 0.000,  0.000, 0.0), Vec3(-4.662, -4.324, 0.0), 100.0)
        }
    });

    // 2. Cometa de alta excentricidad (ideal para ver precesión numérica en Euler)
    lists.push_back({"Cometa Excentrico", "e ~ 0.86 | Paso rasante por perihelio", 1, 1e-4, 1.0/300.0, 3, 55.0f, {520.0f, 360.0f},
        {
            Particle(Vec3(-4.0, 0.0, 0.0), Vec3(0.0, -0.068, 0.0), 500.0),
            Particle(Vec3(-4.8, 0.0, 0.0), Vec3(0.0,  34.07, 0.0), 1.0)
        }
    });

    // 3. Sistema binario con planeta circumbinario
    lists.push_back({"Sistema Binario", "Dos estrellas centrales + planeta exterior", 1.0, 1e-3, 1.0/120.0, 2, 55.0f, {520.0f, 360.0f},
        {
            Particle(Vec3(-1.0, 0.0, 0.0), Vec3(0.0, -7.07, 0.0), 200.0),
            Particle(Vec3( 1.0, 0.0, 0.0), Vec3(0.0,  7.07, 0.0), 200.0),
            Particle(Vec3( 0.0, 4.5, 0.0), Vec3(-9.43, 0.0, 0.0), 0.5)
        }
    });

    return lists;
}

void Presets::Apply(const ScenarioPreset& preset, World& world, UniversalGravity& gravity) {
    world.ClearParticles();
    gravity.gravity(preset.G, preset.softening);
    for (const auto& p : preset.initialParticles) {
        world.AddParticle(p);
    }
}

} 

    