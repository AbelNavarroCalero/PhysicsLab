#include "simulations/Simulation.h"
#include "physics/Physics.h"
#include "integrators/EulerIntegrator.h"
#include <optional>

using namespace PhysicsLab::analysis;
using namespace PhysicsLab::physics;
using namespace PhysicsLab::simulation;
using namespace std;


    Simulation::Simulation(World& Mundo, double dt, double finaltime)
        : Mundo(Mundo), dt(dt), finaltime(finaltime)
        {
        }

    void Simulation::Run(bool DataRecord){
        while(Mundo.GetTime()<=finaltime){
            if(DataRecord){
                recorder.Record(Mundo.GetTime(), Mundo.GetParticles());
            }
            Mundo.Step(dt);
        }
    }

    void Simulation::Step(bool DataRecord){
        if(DataRecord){
            recorder.Record(Mundo.GetTime(), Mundo.GetParticles());
        }
        Mundo.Step(dt);
    }

    const DataRecorder& Simulation::GetRecorder() const{
        return recorder;
    }

    const Particle& Simulation::GetParticle(size_t i) const{
        return Mundo.GetParticle(i);
    }

    const std::vector<Particle>& Simulation::GetParticles() const{
        return Mundo.GetParticles();
    }

    const double Simulation::GetTime() const{
        return Mundo.GetTime();
    }