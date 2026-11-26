#include "analysis/DataRecorder.h"
#include "physics/Physics.h"

using namespace PhysicsLab::physics;
using namespace PhysicsLab::analysis;

    DataRecorder::DataRecorder()
        {
        }

    void DataRecorder::Record(double time, const std::vector<Particle>& particles){
        Sample s;
        s.time=time;
        s.particles=particles;
        samples.push_back(s);
    }

    const std::vector<Sample>& DataRecorder::GetSamples() const{
        return samples;
    }

    void DataRecorder::Clear(){
        samples.clear();
    }

    size_t DataRecorder::GetNumber() const{
        return samples.size();
    }

    const Sample& DataRecorder::GetSample(size_t i) const{
        return samples.at(i);
    }



