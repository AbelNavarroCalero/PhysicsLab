#pragma once

#include "analysis/Sample.h"
#include "physics/Physics.h"
#include <vector>

namespace PhysicsLab::analysis{

    class DataRecorder{

        private:

        std::vector<Sample> samples;

        public:

        DataRecorder();

        void Record(double time, const std::vector<PhysicsLab::physics::Particle>& particles);

        const std::vector<Sample>& GetSamples() const;

        void Clear();

        size_t GetNumber() const;

        const Sample& GetSample(size_t i) const;
    };
}