#pragma once
#include <vector>
#include <deque>
#include <string>
#include <raylib.h>
#include "simulations/World.h"
#include "simulations/Presets.h"

namespace PhysicsLab::ui{

    struct UIActions{
        int selectedScenario = -1;
        int selectedIntegrator = -1;
        bool togglePause = false;
        bool resetScenario = false;
    };

    class Render{
        public:

        Render(int ScreenWidth, int screenHeight);

        void RecordTrails(const World& world);

        void ClearTrails(size_t particleCount);

        UIActions Draw(const World& world, const std::vector<simulation::ScenarioPreset>& scenarios, int activeScenarioIdx, int activeIntegratorIdx, bool isPaused);


        private:

        int m_width;
        int m_height;
        float m_scale = 50.0f;
        Vector2 m_offset = {640.0f, 360.0f};
        std::vector<std::deque<Vec3>> m_trails;

        void DrawGrid() const;
        void DrawTrailsAndBodies(const World& world) const;
        bool DrawButton(Rectangle bounds, const char* text, bool active) const;
    };
}
