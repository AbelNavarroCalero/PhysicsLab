#include "graphics/DebugDraw.h"
#include <raylib.h>
#include "physics/Physics.h"
using namespace PhysicsLab::physics;

    void DebugDraw::DrawParticle(const Particle& p){
        float screenX=640.0f+p.position.x*50.0f;
        float screenY=360.0f-p.position.y*50.0f;

        DrawCircle(screenX, screenY, 8, RED);
    }
