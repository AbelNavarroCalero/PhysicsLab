#pragma once

#include "simulations/World.h"
#include "physics/Physics.h"
#include <vector>

namespace PhysicsLab::experiments{

    class ProjectileMotion{

        public:

        enum class Metric {
            Height,
            Distance,
            FlightTime
        };

        enum class OptimizationMode{
            Maximize,
            Minimize
        };

        struct OptimizationResult {
            double parameter;
            double value;
        };

        struct ProjectileResult{
            double angle;
            double height;
            double distance;
            double flightTime;
            double score;
        };

        static bool RequiresTrajectory(Metric metric);

        static World Build(const PhysicsLab::physics::Particle& p, const std::vector<Force*>& forces, const Integrator& i);

        static OptimizationResult Optimize(const PhysicsLab::physics::Particle& p, LaunchForce& launch, const std::vector<Force*>& forces, const Integrator& i, 
                                    double addangle, double minangle, double maxangle, double timestep, double tfinal, 
                                    Metric metric, OptimizationMode mode, bool DataRecord);

        static ProjectileResult OptimizeWeighted(const PhysicsLab::physics::Particle& p, LaunchForce& launch, const std::vector<Force*>& forces, const Integrator& i,
                                    double addangle, double minangle, double maxangle, double timestep, double tfinal, double Ga, double Gd, double Gf);

        private:

        static double GetMetricValue(const PhysicsLab::physics::Particle& p, Metric metric);

        static bool IsBetter(double value, double current, OptimizationMode mode);

    };
}