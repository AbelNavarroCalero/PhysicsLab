#pragma once
#include <vector>
#include <string>
#include <raylib.h>
#include "physics/Physics.h"
#include "simulations/World.h"

namespace PhysicsLab::simulation{

struct ScenarioPreset{
    std::string name;
    std::string subtitle;
    double G;
    double softening;
    double dt;
    int substeps;
    float pixelsPerMeter;
    Vector2 screenOffset;
    std::vector<physics::Particle> initialParticles;
};

class Presets {
    public:
    static std::vector<ScenarioPreset> GetDefaultScenarios();
    
    static void Apply(const ScenarioPreset& preset, World& world, physics::UniversalGravity& gravity);

};

}