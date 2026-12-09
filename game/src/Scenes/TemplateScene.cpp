#include "Scenes/TemplateScene.hpp"

#pragma region To other scenes
/*
void ToGameplay(void *ptr)
{
    // Just change the finishScreen to the Gameplay
    ((OtherScene *)ptr)->ChangeScene(OtherScene);
    TraceLog(LOG_DEBUG, "Transitioning to OtherScene scene...");
};
*/
#pragma endregion

// Constructor
TemplateScene::TemplateScene() : Scene(UNKNOWN)
{
    backgroundColor = GREEN;
};

#pragma region Loop Methods

void TemplateScene::InitScene() {
    // Initialize scene elements here (e.g., load textures, set up UI, etc.)
};

void TemplateScene::UpdateScreen(double deltaTime)
{
    // Update base scene logic (e.g., handle input, update UI, etc.)
    Scene::UpdateScreen(deltaTime);
};

void TemplateScene::DrawScreen()
{
    // Draw the title screen elements here (e.g., background, title text, buttons, etc.)
    // Background
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), backgroundColor);
    // Draw buttons and other UI elements
    canvas.Draw();
};

void TemplateScene::UnloadScreen() {
    // Unload scene resources here (e.g., textures, sounds, etc.)
};

#pragma endregion

#pragma region Control Methods

void TemplateScene::OnMouseDown()
{
    // Handle mouse click events here (e.g., check if buttons are clicked)
    canvas.UpdateScreen(mousePosition);
};

void TemplateScene::OnKeyPressed(KeyboardKey k)
{
    // Handle key press events here (e.g., check if specific keys are pressed)
    canvas.UpdateKeyboard(k);
};

void TemplateScene::OnKeyUp(KeyboardKey k){

}

void TemplateScene::OnCollision(GameObject2D *obj1, GameObject2D *obj2)
{
}

#pragma endregion