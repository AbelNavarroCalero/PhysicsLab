#pragma once
#include <raylib.h>

class Renderer{
    public:

    Renderer();

    ~Renderer();

    void Begin();

    void End();

    void Clear(Color color);
};