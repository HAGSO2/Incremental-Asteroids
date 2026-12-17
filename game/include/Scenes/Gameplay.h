#include "ProgramFlow/Scene.h"
#include "EngineObjects/MultiTexture.h"
#include "AssetsPath.hpp"
#include "Scenes/Gameplay_definitions.h"
#include "GameObjects/Player.h"
#include "GameObjects/Projectile.h"
#include "GameObjects/Asteroid.h"
#include "GameState.h"

/*struct Background
{
    //string path_1;
    // Texture2D layer_1;
    // Vector2 position_1;
    //string path_2;
    // Texture2D layer_2;
    // Vector2 position_2;
    // Vector2 size_2;
    //Background(const std::string p1, const std::string p2) : path_1(p1), path_2(p2), layer_1{0}, position_1{0, 0}, layer_2{0}, position_2{0, 0}, size_2{0, 0} {}
};*/

class Gameplay : public Scene
{
    GameState *gameState; // Store the game state, including upgrades and money

    //Background *background = nullptr; // Background structure to hold background images and their properties
    MultiTexture *background[2];
    Vector2 centerposition;           // Center point for spawning asteroids
    Player *player;
    Laser *laser;
    GameObject2D *shield;

    float asteroidSpawnTimer = 0.0f; // Timer to control asteroid spawning

    // vector<Projectile *> projectiles; // Store active projectiles
    // vector<Asteroid *> asteroids;     // Store active asteroids

    int scorenum; // Store the score text to display on the screen
    int livesnum; // Store the lives text to display on the screen

    double upgradeTimers[6];

public:
    Gameplay(Music m, GameState *state);
    ~Gameplay() = default; // NOTE: player is deleted on unload screen
    void InitScene() override;
    void UpdateScreen(double deltaTime) override;
    void DrawScreen() override;
    void UnloadScreen() override;
    void OnMouseDown() override;
    void OnKeyPressed(KeyboardKey) override;
    void OnKeyUp(KeyboardKey) override;
    void OnCollision(GameObject2D *obj1, GameObject2D *obj2) override;

    void Save(json &out) const override {};
    void Load(const json &in) override;

private:
    void CreateRandomAsteroid(float screenWidth,
                              float screenHeight,
                              float minDistance);
    void Defeat();
    void FireProjectile();
};