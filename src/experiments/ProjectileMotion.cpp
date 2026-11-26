#include "experiments/ProjectileMotion.h"
#include "physics/Physics.h"
#include "simulations/Simulation.h"

using namespace PhysicsLab::physics;
using namespace PhysicsLab::simulation;

namespace PhysicsLab::experiments{

    World ProjectileMotion::Build(const Particle& p, const std::vector<Force*>& forces, const Integrator& i){
        World Mundo;

        Mundo.AddParticle(p);
        Mundo.SetIntegrator(i);

        for(Force* force : forces){
            Mundo.AddForce(force);
        }

        return Mundo;

    }

    double ProjectileMotion::GetMetricValue(const Particle& p, Metric metric){
        switch(metric){
            case Metric::Height:
                return p.position.y;
            case Metric::Distance:
                return p.position.x;
        }
        
        return 0.0;
    }

    bool ProjectileMotion::IsBetter(double value, double current, OptimizationMode mode){
        switch(mode){
            case OptimizationMode::Maximize:
                return value>current;
            case OptimizationMode::Minimize:
                return value<current;
        }

        return false;
    }

    bool ProjectileMotion::RequiresTrajectory(Metric metric){
        switch(metric){
            case Metric::Height:
                return true;

            case Metric::Distance:
            case Metric::FlightTime:
                return false;
    }

    return false;
}

    ProjectileMotion::OptimizationResult ProjectileMotion::Optimize(const PhysicsLab::physics::Particle& p, LaunchForce& launch, const std::vector<Force*>& forces, 
                                                                    const Integrator& i, double addangle, double minangle, double maxangle, double timestep, 
                                                                    double tfinal, Metric metric, OptimizationMode mode, bool DataRecord){
        
        World Mundo;
        
        ProjectileMotion::OptimizationResult result;

        double bestvalue;
        bool firstExperiment = true;

        for(double j = minangle; j <= maxangle; j += addangle){
            launch.SetAngle(j);

            std::vector<Force*> experimentforce = forces;
            experimentforce.push_back(&launch);

            World Mundo = ProjectileMotion::Build(p, experimentforce, i);

            Simulation sim(Mundo, timestep, tfinal);

            double value;


        if(RequiresTrajectory(metric)){
            double trajectoryValue = p.position.y;

            while(sim.GetTime() < tfinal){
                sim.Step(false);

                Particle aux = sim.GetParticle(0);

                double currentValue = GetMetricValue(aux, metric);

                    if(IsBetter(currentValue, trajectoryValue, mode)){
                    trajectoryValue = currentValue;
                }
            }
            value = trajectoryValue;
        }

        else{
            sim.Run(false);

            Particle aux = sim.GetParticle(0);

            value = GetMetricValue(aux, metric);
        }

        if(firstExperiment)
        {
            bestvalue = value;

            result.parameter = j;
            result.value = value;

            firstExperiment = false;
        }
        else if(IsBetter(value, bestvalue, mode))
        {
            bestvalue = value;

            result.parameter = j;
            result.value = value;
        }
    }

    return result;
}

    ProjectileMotion::ProjectileResult ProjectileMotion::OptimizeWeighted(const PhysicsLab::physics::Particle& p, LaunchForce& launch, const std::vector<Force*>& forces, const Integrator& i,
                                                                                double addangle, double minangle, double maxangle, double timestep, double tfinal, double Ga, double Gd, double Gf){
        std::vector<ProjectileResult> result;
        ProjectileResult current;
        ProjectileResult bestresult;

        bool firstangle = true;
        bool firststep = true;
        bool firstresult = true;
        double maxheight;
        double maxdistance;
        double maxtime;

        for(double j = minangle; j<=maxangle; j+=addangle){

            launch.SetAngle(j);

            std::vector<Force*> experimentforce = forces;
            experimentforce.push_back(&launch);

            World Mundo = ProjectileMotion::Build(p, experimentforce, i);

            Simulation sim(Mundo, timestep, tfinal);

            current.height = 0;

            while(sim.GetTime() < tfinal){
                
                sim.Step(false);

                Particle aux = sim.GetParticle(0);

                if(firststep){
                    current.height= aux.position.y;
                    firststep=false;
                }
                else{
                    if(aux.position.y>=current.height){
                        current.height=aux.position.y;
                    }
                }   
            }
                Particle aux = sim.GetParticle(0);

                current.distance = aux.position.x - p.position.x;
                current.flightTime = sim.GetTime();
                current.angle = j;

                result.push_back(current);

                if(firstangle){
                    maxdistance=current.distance;
                    maxheight=current.height;
                    maxtime=current.flightTime;
                    firstangle = false;
                }
                else{
                    if(current.distance>=maxdistance)
                        maxdistance=current.distance;
                    if(current.height>=maxheight)
                        maxheight=current.height;
                    if(current.flightTime>=maxtime)
                        maxtime=current.flightTime;
                }
                firststep=true;  
                }

                for(ProjectileResult& current : result){
                    current.score = (Ga*current.height/maxheight)+(Gd*current.distance/maxdistance)+(Gf*current.flightTime/maxtime);

                    if(firstresult){
                        bestresult=current;
                        firstresult = false;
                    }
                    else{
                        if(current.score>=bestresult.score){
                            bestresult=current;

                        }

                    }
                }

                return bestresult;

        }



}
                                                                    
