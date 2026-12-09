#include "ProgramFlow/Scene.h"
#include "GameState.h"

using namespace std;

class UpgradeScreen : public Scene
{
    GameState *gameState; // Store the game state, including upgrades and money

public:
    UpgradeScreen(GameState *state);
    ~UpgradeScreen() = default;

    void InitScene() override;
    void UpdateScreen(double deltaTime) override;
    void DrawScreen() override;
    void UnloadScreen() override;
    void OnMouseDown() override;
    void OnKeyPressed(KeyboardKey) override;
    void OnKeyUp(KeyboardKey) override{};
    void OnCollision(GameObject2D *obj1, GameObject2D *obj2) override;

    void Save(json &out) const override {};
    void Load(const json &in) override;

    void AddUpgrade(int id);

private:
    
};