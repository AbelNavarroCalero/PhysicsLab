#pragma once

#include "math/Math.h"
#include "physics/Physics.h"

class LaunchForce : public Force{

    private:

    double F;
    double angle;
    double duration;
    Vec3 force;

    public:

    LaunchForce(double F, double angle, double duration);

    void Apply(PhysicsLab::physics::Particle& p, double time) const override;

    void SetAngle(double newangle);

};