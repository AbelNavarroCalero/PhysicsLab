#include "ui/Render.h"

namespace PhysicsLab::ui {

Render::Render(int screenWidth, int screenHeight)
    : m_width(screenWidth), m_height(screenHeight) {}

void Render::ClearTrails(size_t particleCount) {
    m_trails.assign(particleCount, std::deque<Vec3>{});
}

void Render::RecordTrails(const World& world) {
    const auto& particles = world.GetParticles();
    if (m_trails.size() != particles.size()) {
        ClearTrails(particles.size());
    }

    constexpr size_t maxTrailPoints = 2500;
    for (size_t i = 0; i < particles.size(); ++i) {
        m_trails[i].push_back(particles[i].position);
        if (m_trails[i].size() > maxTrailPoints) {
            m_trails[i].pop_front();
        }
    }
}

void Render::DrawGrid() const {
    const Color gridColor = {28, 32, 42, 255};
    const Color axisColor = {55, 65, 85, 255};

    // Líneas verticales cada 1 metro físico
    for (float x = m_offset.x; x < m_width; x += m_scale)
        DrawLine(static_cast<int>(x), 0, static_cast<int>(x), m_height, gridColor);
    for (float x = m_offset.x - m_scale; x > 0; x -= m_scale)
        DrawLine(static_cast<int>(x), 0, static_cast<int>(x), m_height, gridColor);

    // Líneas horizontales cada 1 metro físico
    for (float y = m_offset.y; y < m_height; y += m_scale)
        DrawLine(0, static_cast<int>(y), m_width, static_cast<int>(y), gridColor);
    for (float y = m_offset.y - m_scale; y > 0; y -= m_scale)
        DrawLine(0, static_cast<int>(y), m_width, static_cast<int>(y), gridColor);

    // Ejes principales X=0 e Y=0
    DrawLine(static_cast<int>(m_offset.x), 0, static_cast<int>(m_offset.x), m_height, axisColor);
    DrawLine(0, static_cast<int>(m_offset.y), m_width, static_cast<int>(m_offset.y), axisColor);
}

void Render::DrawTrailsAndBodies(const World& world) const {
    static const Color palette[] = {
        {255, 200, 87, 255},   // Dorado
        {86, 196, 255, 255},   // Cian
        {130, 235, 145, 255},  // Verde menta
        {255, 118, 148, 255}   // Coral
    };

    // 1. Estelas con degradado
    for (size_t p = 0; p < m_trails.size(); ++p) {
        Color col = palette[p % 4];
        for (size_t i = 1; i < m_trails[p].size(); ++i) {
            Vector2 p1 = {
                m_offset.x + static_cast<float>(m_trails[p][i - 1].x) * m_scale,
                m_offset.y - static_cast<float>(m_trails[p][i - 1].y) * m_scale
            };
            Vector2 p2 = {
                m_offset.x + static_cast<float>(m_trails[p][i].x) * m_scale,
                m_offset.y - static_cast<float>(m_trails[p][i].y) * m_scale
            };
            float alpha = static_cast<float>(i) / static_cast<float>(m_trails[p].size());
            DrawLineEx(p1, p2, 2.0f, Fade(col, alpha * 0.85f));
        }
    }

    // 2. Cuerpos (radio ligeramente escalado según masa)
    const auto& particles = world.GetParticles();
    for (size_t p = 0; p < particles.size(); ++p) {
        Color col = palette[p % 4];
        Vector2 pos = {
            m_offset.x + static_cast<float>(particles[p].position.x) * m_scale,
            m_offset.y - static_cast<float>(particles[p].position.y) * m_scale
        };
        float radius = (particles[p].mass > 150.0) ? 9.0f : 6.0f;
        DrawCircleV(pos, radius + 3.0f, Fade(col, 0.25f)); // Halo suave
        DrawCircleV(pos, radius, col);
    }
}

bool Render::DrawButton(Rectangle bounds, const char* text, bool active) const {
    Vector2 mouse = GetMousePosition();
    bool hovered = CheckCollisionPointRec(mouse, bounds);
    bool clicked = hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

    Color bg = active  ? Color{46, 115, 210, 255}
             : hovered ? Color{52, 60, 78, 255}
                       : Color{34, 39, 52, 255};
    Color border = active ? Color{110, 175, 255, 255} : Color{65, 75, 95, 255};

    DrawRectangleRec(bounds, bg);
    DrawRectangleLinesEx(bounds, 1.0f, border);
    DrawText(text, static_cast<int>(bounds.x + 12), static_cast<int>(bounds.y + 8), 16, RAYWHITE);

    return clicked;
}

UIActions Render::Draw(const World& world,
                         const std::vector<simulation::ScenarioPreset>& scenarios,
                         int activeScenarioIdx,
                         int activeIntegratorIdx,
                         bool isPaused) {
    UIActions actions;

    // Sincronizar cámara con el escenario activo
    if (activeScenarioIdx >= 0 && activeScenarioIdx < static_cast<int>(scenarios.size())) {
        m_scale = scenarios[activeScenarioIdx].pixelsPerMeter;
        m_offset = scenarios[activeScenarioIdx].screenOffset;
    }

    ClearBackground({15, 18, 25, 255});
    DrawGrid();
    DrawTrailsAndBodies(world);

    // --- PANEL LATERAL DERECHO (HUD) ---
    const float panelW = 290.0f;
    const float panelX = static_cast<float>(m_width) - panelW;
    DrawRectangle(static_cast<int>(panelX), 0, static_cast<int>(panelW), m_height, {22, 26, 36, 240});
    DrawLine(static_cast<int>(panelX), 0, static_cast<int>(panelX), m_height, {55, 65, 85, 255});

    float x = panelX + 18.0f;
    float w = panelW - 36.0f;
    float y = 20.0f;

    DrawText("PHYSICSLAB ENGINE", static_cast<int>(x), static_cast<int>(y), 20, RAYWHITE);
    y += 26.0f;
    DrawText("N-Body Numerical Solver", static_cast<int>(x), static_cast<int>(y), 14, {140, 155, 180, 255});
    y += 32.0f;

    // Sección 1: Integradores
    DrawText("INTEGRADOR [1-4]", static_cast<int>(x), static_cast<int>(y), 14, {120, 175, 255, 255});
    y += 22.0f;
    const char* intNames[] = {"1. Euler", "2. Symplectic Euler", "3. Velocity Verlet", "4. Runge-Kutta 4 (RK4)"};
    for (int i = 0; i < 4; ++i) {
        if (DrawButton({x, y, w, 32.0f}, intNames[i], activeIntegratorIdx == i)) {
            actions.selectedIntegrator = i;
        }
        y += 38.0f;
    }
    if (IsKeyPressed(KEY_ONE))   actions.selectedIntegrator = 0;
    if (IsKeyPressed(KEY_TWO))   actions.selectedIntegrator = 1;
    if (IsKeyPressed(KEY_THREE)) actions.selectedIntegrator = 2;
    if (IsKeyPressed(KEY_FOUR))  actions.selectedIntegrator = 3;

    y += 14.0f;

    // Sección 2: Escenarios
    DrawText("EXPERIMENTOS [F1-F3]", static_cast<int>(x), static_cast<int>(y), 14, {120, 175, 255, 255});
    y += 22.0f;
    for (int i = 0; i < static_cast<int>(scenarios.size()); ++i) {
        if (DrawButton({x, y, w, 32.0f}, scenarios[i].name.c_str(), activeScenarioIdx == i)) {
            actions.selectedScenario = i;
        }
        y += 38.0f;
    }
    if (IsKeyPressed(KEY_F1) && scenarios.size() > 0) actions.selectedScenario = 0;
    if (IsKeyPressed(KEY_F2) && scenarios.size() > 1) actions.selectedScenario = 1;
    if (IsKeyPressed(KEY_F3) && scenarios.size() > 2) actions.selectedScenario = 2;

    y += 14.0f;

    // Sección 3: Controles de reproducción
    float halfW = (w - 8.0f) * 0.5f;
    if (DrawButton({x, y, halfW, 32.0f}, isPaused ? "Reanudar" : "Pausar", isPaused) || IsKeyPressed(KEY_SPACE)) {
        actions.togglePause = true;
    }
    if (DrawButton({x + halfW + 8.0f, y, halfW, 32.0f}, "Reiniciar", false) || IsKeyPressed(KEY_R)) {
        actions.resetScenario = true;
    }
    y += 48.0f;

    // Sección 4: Telemetría en vivo
    DrawText("TELEMETRIA", static_cast<int>(x), static_cast<int>(y), 14, {120, 175, 255, 255});
    y += 22.0f;
    DrawText(TextFormat("Tiempo: %.2f s", world.GetTime()), static_cast<int>(x), static_cast<int>(y), 16, LIGHTGRAY);
    y += 22.0f;
    DrawText(TextFormat("Cuerpos: %d", static_cast<int>(world.GetParticles().size())), static_cast<int>(x), static_cast<int>(y), 16, LIGHTGRAY);
    y += 22.0f;
    if (activeScenarioIdx >= 0 && activeScenarioIdx < static_cast<int>(scenarios.size())) {
        DrawText(TextFormat("dt: %.5f s (x%d)", scenarios[activeScenarioIdx].dt, scenarios[activeScenarioIdx].substeps),
                 static_cast<int>(x), static_cast<int>(y), 16, LIGHTGRAY);
    }

    return actions;
}

} // namespace PhysicsLab::ui