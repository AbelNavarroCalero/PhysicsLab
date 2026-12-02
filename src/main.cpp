#include "graphics/DebugDraw.h"
#include "graphics/Renderer.h"
#include "math/Math.h"
#include "physics/Physics.h"
#include "simulations/World.h"
#include "analysis/DataRecorder.h"
#include "simulations/Simulation.h"
#include "experiments/ProjectileMotion.h"
#include "integrators/Integrators.h"
#include "ui/Render.h"
#include "simulations/Presets.h"
#include <raylib.h>
#include <iomanip>
#include <iostream>
#include <cmath>
#include <deque>
#include <string>
#include <vector>


using namespace std;
using namespace PhysicsLab::physics;
using namespace PhysicsLab::analysis;
using namespace PhysicsLab::simulation;
using namespace PhysicsLab::experiments;
using namespace PhysicsLab::ui;

int main(){

    //VISUALIZACIÓN TIRO PARABÓLICO.
    /*
    InitWindow(1280, 720, "PhysicsLab-Test1");

    SetTargetFPS(60);

    Particle pelota(
        (Vec3(-5,2,0)),
        (Vec3(0,0,0)),
        (1),
        (Vec3())
    );

    

    DataRecorder recorder;

    LaunchForce lanzamiento(100, 45, 0.1);

    UniformGravity gravedad(Vec3(0,-9.8,0));

    EulerIntegrator integrador;

    vector<Force*> fuerzas={&lanzamiento, &gravedad};

    World Mundo= ProjectileMotion::Build(pelota, fuerzas, integrador);

    const double dt=1/60.;

    const double tfinal=3;

    Simulation sim(Mundo, dt, tfinal);

    while(!WindowShouldClose() && sim.GetTime()<=tfinal){

        BeginDrawing();

        ClearBackground(BLACK);

        DebugDraw::DrawParticle(sim.GetParticle(0));


        EndDrawing();

        sim.Step(false);

        cout << sim.GetTime() << endl;
        cout << sim.GetParticle(0) << endl;        

    } 

    //cout << sim.recorder.GetNumber() << endl;

    CloseWindow();

    */
    

    // OPTIMIZACIÓN DE ÁNGULOS
    /*
   
   bool DataRecord=true;
    

    // Partícula inicial.
    Particle pelota(
        Vec3(-5, 2, 0),
        Vec3(0, 0, 0),
        1,
        Vec3()
    );

    // Fuerzas.
    LaunchForce lanzamiento(100, 45, 0.1);
    UniformGravity gravedad(Vec3(0, -9.8, 0));

    // Integrador.
    EulerIntegrator integrador;

    vector<Force*> fuerzas = { &gravedad };

    // Parámetros de optimización.
    double addangle = 0.1;
    double minangle = 0;
    double maxangle = 90;

    double dt = 0.001;
    double tfinal = 5;

    double Ga = 0.5;
    double Gd = 0.4;
    double Gf = 0.1;

    // Ejecutar optimización.
    ProjectileMotion::ProjectileResult resultado =
        ProjectileMotion::OptimizeWeighted(
            pelota,
            lanzamiento,
            fuerzas,
            integrador,
            addangle,
            minangle,
            maxangle,
            dt,
            tfinal,
            Ga,
            Gd,
            Gf
        );

    // Mostrar resultados.
    cout << fixed << setprecision(4);

    cout << "\n===== OPTIMIZACION DE LANZAMIENTO =====\n";

    cout << "Angulo optimo: "
         << resultado.angle << " grados\n";

    cout << "Altura maxima: "
         << resultado.height << " m\n";

    cout << "Distancia horizontal: "
         << resultado.distance << " m\n";

    cout << "Tiempo de vuelo: "
         << resultado.flightTime << " s\n";

    cout << "Score: "
         << resultado.score << "\n";

    return 0;
    */
    
   //PRUEBAS GRAVITACIÓN
    /*

    InitWindow(1280, 720, "PhysicsLab - Trayectorias 3 Cuerpos");
    SetTargetFPS(60);

    // 1. Integradores disponibles
    SympleticEulerIntegrator symEuler;
    VerletIntegrator verlet;
    RK4Integrator rk4;
    string nombreIntegrador = "RK4 (Teclas 1, 2, 3 para cambiar)";

    // 2. Gravedad universal (usando tu método gravity(G, softening))
    UniversalGravity gravedad;
    gravedad.gravity(1.0, 1e-4);

    // 3. Configurar el Mundo con las 3 partículas (coreografía en "8")
    World mundo;
    mundo.AddParticle(Particle(Vec3(-3.880,  0.972, 0.0), Vec3( 2.331,  2.162, 0.0), 100.0));
    mundo.AddParticle(Particle(Vec3( 3.880, -0.972, 0.0), Vec3( 2.331,  2.162, 0.0), 100.0));
    mundo.AddParticle(Particle(Vec3( 0.000,  0.000, 0.0), Vec3(-4.662, -4.324, 0.0), 100.0));
    mundo.AddInteraction(&gravedad);
    mundo.SetIntegrator(rk4);

    // 4. Historial de posiciones (una cola por partícula) y sus colores
    const size_t maxPuntos = 800;
    vector<deque<Vec3>> estelas(3);
    Color colores[3] = { GOLD, SKYBLUE, LIME };

    const double dt = 1.0 / 120.0;

    while (!WindowShouldClose()) {
        // --- CONTROLES EN TIEMPO REAL ---
        if (IsKeyPressed(KEY_ONE)) {
            mundo.SetIntegrator(symEuler);
            nombreIntegrador = "Symplectic Euler";
        }
        if (IsKeyPressed(KEY_TWO)) {
            mundo.SetIntegrator(verlet);
            nombreIntegrador = "Velocity Verlet";
        }
        if (IsKeyPressed(KEY_THREE)) {
            mundo.SetIntegrator(rk4);
            nombreIntegrador = "RK4";
        }
        if (IsKeyPressed(KEY_C)) {
            for (auto& e : estelas) e.clear();
        }

        // --- FÍSICA (2 sub-pasos por frame a dt = 1/120 s) ---
        for (int s = 0; s < 2; ++s) {
            mundo.Step(dt);

            const auto& particulas = mundo.GetParticles();
            for (size_t i = 0; i < particulas.size(); ++i) {
                estelas[i].push_back(particulas[i].position);
                if (estelas[i].size() > maxPuntos) {
                    estelas[i].pop_front();
                }
            }
        }

        // --- DIBUJADO ---
        BeginDrawing();
        ClearBackground(BLACK);

        // 1. Dibujar las 3 trayectorias con degradado
        for (size_t p = 0; p < estelas.size(); ++p) {
            for (size_t i = 1; i < estelas[p].size(); ++i) {
                float x1 = 640.0f + estelas[p][i - 1].x * 50.0f;
                float y1 = 360.0f - estelas[p][i - 1].y * 50.0f;
                float x2 = 640.0f + estelas[p][i].x * 50.0f;
                float y2 = 360.0f - estelas[p][i].y * 50.0f;

                float alpha = static_cast<float>(i) / estelas[p].size();
                DrawLineEx({x1, y1}, {x2, y2}, 2.0f, Fade(colores[p], alpha));
            }
        }

        // 2. Dibujar los 3 cuerpos encima de sus estelas
        const auto& particulas = mundo.GetParticles();
        for (size_t p = 0; p < particulas.size(); ++p) {
            float sx = 640.0f + particulas[p].position.x * 50.0f;
            float sy = 360.0f - particulas[p].position.y * 50.0f;
            DrawCircleV({sx, sy}, 7.0f, colores[p]);
        }

        // 3. Información en pantalla
        DrawText(TextFormat("Integrador: %s", nombreIntegrador.c_str()), 20, 20, 20, RAYWHITE);
        DrawText(TextFormat("Tiempo: %.2f s  |  [1] SymEuler  [2] Verlet  [3] RK4  [C] Limpiar estela", mundo.GetTime()), 20, 48, 18, GRAY);

        EndDrawing();
    }

    CloseWindow();
    */


    InitWindow(1280, 720, "PhysicsLab - N-Body Simulation Engine");
    SetTargetFPS(60);

    EulerIntegrator Euler;
    SympleticEulerIntegrator symEuler;
    VerletIntegrator verlet;
    RK4Integrator rk4;
    Integrator* integrators[] = { &Euler, &symEuler, &verlet, &rk4 };

    UniversalGravity gravity;
    World world;
    world.AddInteraction(&gravity);

    auto scenarios = Presets::GetDefaultScenarios();
    int activeScenario = 0;
    int activeIntegrator = 2; // Arranca en RK4
    bool paused = false;

    Presets::Apply(scenarios[activeScenario], world, gravity);
    world.SetIntegrator(*integrators[activeIntegrator]);

    Render renderer(1280, 720);
    renderer.ClearTrails(world.GetParticles().size());

    while (!WindowShouldClose()) {
        if (!paused) {
            const auto& cfg = scenarios[activeScenario];
            for (int s = 0; s < cfg.substeps; ++s) {
                world.Step(cfg.dt);
                renderer.RecordTrails(world);
            }
        }

        BeginDrawing();
        UIActions actions = renderer.Draw(world, scenarios, activeScenario, activeIntegrator, paused);
        EndDrawing();

        if (actions.togglePause) paused = !paused;
        if (actions.selectedIntegrator >= 0) {
            activeIntegrator = actions.selectedIntegrator;
            world.SetIntegrator(*integrators[activeIntegrator]);
        }
        if (actions.selectedScenario >= 0 || actions.resetScenario) {
            if (actions.selectedScenario >= 0) activeScenario = actions.selectedScenario;
            Presets::Apply(scenarios[activeScenario], world, gravity);
            renderer.ClearTrails(world.GetParticles().size());
        }
    }

    CloseWindow();
    return 0;
}

