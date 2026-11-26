#include "graphics/Renderer.h"
#include <raylib.h>

    Renderer::Renderer(){
        InitWindow(1280, 720, "PhysicsLab");
    }

    Renderer::~Renderer(){
        CloseWindow();
    }

    void Renderer::Begin(){
        BeginDrawing();
    }

    void Renderer::End(){
        EndDrawing();
    }

    void Renderer::Clear(Color color){
        ClearBackground(color);
    }

