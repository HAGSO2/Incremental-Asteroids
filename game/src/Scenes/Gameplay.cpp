#include "Scenes/Gameplay.h"
#include <raylib.h>
#include <raymath.h>

#pragma region To other scenes

void Gameplay::Defeat()
{
  finishScreen = UPGRADES;
}

#pragma endregion

#pragma region Loop Methods

// Constructor
Gameplay::Gameplay(Music m, GameState *state)
    : Scene(GAMEPLAY, OS_BY_LAYERS, m, NUMBER_LAYERS, {0, GL_ASTEROID, GL_PROJECTILE | GL_UNBREAKABLE, 0}), scorenum(0),
      livesnum(PLAYER_LIVES), gameState(state), upgradeTimers{-1, -1, -1, -1, -1, -1}, laser(nullptr), shield(nullptr),
      background(new Background(BACKGROUND_1, BACKGROUND_2)), centerposition({GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f})
{
  // this mask: {0, GL_ASTEROID, GL_PROJECTILE | GL_UNBREAKABLE, 0} means:
  // - Layer 0 (GL_NONE) does not collide with any other layer.
  // - Layer 1 (GL_PLAYER) collides with layer 2 (GL_ASTEROID).
  // - Layer 2 (GL_ASTEROID) collides with layer 3 (GL_PROJECTILE) and layer 4 (GL_UNBREAKABLE).
  // - Layer 3 (GL_PROJECTILE) does not collide with any other layer by itself.
  // - Layer 4 (GL_UNBREAKABLE) does not collide with any other layer by itself.
  LoadFromFile();

  Asteroid::SetCenterPosition(centerposition);
  Projectile::SetHomingDirections(((LayeredCollisionSystem *)objectSystem)->GetLayer(GL_ASTEROID));
};

void Gameplay::InitScene()
{
  Scene::InitScene(); // Call base class InitScene to handle common
                      // initialization tasks
  // Initialize scene elements here (e.g., load textures, set up UI, etc.)
  // Load background images
  Image bck1 = LoadImage(background->path_1.c_str());
  Image bck2 = LoadImage(background->path_2.c_str());
  // Set background structure
  background->layer_1 = LoadTextureFromImage(bck1);
  background->layer_2 = LoadTextureFromImage(bck2);
  background->size_2 = {(float)bck2.width, (float)bck2.height};
  UnloadImage(bck1);
  UnloadImage(bck2);

  // Set screen limits, 20 units out of visible screen
  SetOffscreenShape();
  SetOffscreenOffset(20);

  player = new Player(centerposition);
  livesnum = PLAYER_LIVES;
  AddGameObject(player);
};

void Gameplay::UpdateScreen(double deltaTime)
{
  // Update base scene logic (e.g., handle input, update UI, etc.)
  Scene::UpdateScreen(deltaTime);

  // Defeat condition
  if (livesnum < 0)
    Defeat();

  // Update asteroids and spawn new ones if needed
  asteroidSpawnTimer += deltaTime;
  if (asteroidSpawnTimer >= ASTEROID_SPAWN_INTERVAL)
  {
    CreateRandomAsteroid(GetScreenWidth(), GetScreenHeight(), ASTEROID_MIN_DISTANCE);
    asteroidSpawnTimer = 0.0f; // Reset the timer
  }

  // Update upgrade timers
  for (int i = 0; i < 6; ++i)
  {
    if (upgradeTimers[i] > 0)
    {
      upgradeTimers[i] -= deltaTime;
      if (upgradeTimers[i] <= 0)
      {
        upgradeTimers[i] = -1; // Ensure it doesn't go below zero
        switch (i)
        {
        case 0:
          // Double shot upgrade expired
          break;
        case 1:
          // Laser upgrade expired
          if (laser != nullptr)
          {
            EraseGameobject(laser);
            laser = nullptr;
          }
          break;
        case 2:
          // Homing shot upgrade expired
          Projectile::SetHomingShots(false);
          break;
        case 3:
          // Invincibility upgrade expired
          player->MakeInvencible(false);
          break;
        case 4:
          // Shield upgrade expired
          if (shield != nullptr)
          {
            EraseGameobject(shield);
            shield = nullptr;
          }
          break;
        case 5:
          // Time slowdown upgrade expired
          Asteroid::Accelerate();
          break;
        default:
          break;
        }
      }
    }
  }
};

void Gameplay::DrawScreen()
{
  // Draw the title screen elements here (e.g., background, title text, buttons,
  // etc.) Background DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(),
  // backgroundColor);
  DrawTexture(background->layer_1, 0, 0, WHITE);
  DrawTexture(background->layer_2, 0, 0, Fade(WHITE, 0.3f));
  DrawTexture(background->layer_2, background->size_2.x, 0, Fade(WHITE, 0.3f));
  DrawTexture(background->layer_2, 0, background->size_2.y, Fade(WHITE, 0.3f));
  DrawTexture(background->layer_2, background->size_2.x, background->size_2.y,
              Fade(WHITE, 0.3f));
  // Draw IU and gameobjects;
  Scene::DrawScreen();
};

void Gameplay::UnloadScreen()
{
  Scene::UnloadScreen();
  // Unload scene resources here (e.g., textures, sounds, etc.)
  UnloadTexture(background->layer_1);
  UnloadTexture(background->layer_2);
};

#pragma endregion

#pragma region Interruptions methods

void Gameplay::OnMouseDown() {
};

void Gameplay::OnKeyPressed(KeyboardKey k)
{
  // Handle key press events here (e.g., check if specific keys are pressed)
  canvas.UpdateKeyboard(k);

  switch (k)
  {
  case KEY_LEFT:
    player->SetRotateLeft();
    break;
  case KEY_RIGHT:
    player->SetRotateRight();
    break;
  case KEY_SPACE:
    FireProjectile();
    break;
  case KEY_D:
    // Double shot upgrade
    if (gameState->upgrades[1].level <= 0 && upgradeTimers[0] <= 0)
      upgradeTimers[0] = gameState->upgrades[1].time;
    break;
  case KEY_L:
    // Laser upgrade
    if (gameState->upgrades[1].level <= 0 && upgradeTimers[1] <= 0)
      upgradeTimers[1] = gameState->upgrades[3].time;
    break;
  case KEY_H:
    // Homing shot upgrade
    if (gameState->upgrades[4].level <= 0 && upgradeTimers[2] <= 0)
    {
      Projectile::SetHomingShots(true);
      upgradeTimers[2] = gameState->upgrades[4].time;
    }
    break;
  case KEY_I:
    // Invencibility upgrade
    if (gameState->upgrades[5].level <= 0 && upgradeTimers[3] <= 0)
    {
      upgradeTimers[3] = gameState->upgrades[5].time;
      player->MakeInvencible(true);
    }
    break;
  case KEY_S:
    // Shield upgrade
    if (gameState->upgrades[6].level <= 0 && upgradeTimers[4] <= 0)
    {
      shield = new Shield(centerposition, ASTEROID_MIN_DISTANCE - 5);
      if (!AddGameObject(shield))
      {
        delete shield;
        shield = nullptr;
      }
      upgradeTimers[2] = gameState->upgrades[4].time;
    }
    break;
  case KEY_T:
    // Time slowdown upgrade
    if (gameState->upgrades[7].level <= 0 && upgradeTimers[5] <= 0)
      break;
    upgradeTimers[5] = gameState->upgrades[7].time;
    Asteroid::Slow();
    break;
  default:
    break;
  }
};

void Gameplay::OnKeyUp(KeyboardKey k)
{
  switch (k)
  {
  case KEY_SPACE:
    if (upgradeTimers[1] > 0 && laser != nullptr)
    {
      EraseGameobject(laser);
      laser = nullptr;
    }
    break;

  default:
    break;
  }
}

void Gameplay::OnCollision(GameObject2D *obj1, GameObject2D *obj2)
{
  // Handle all collisions:

  // Non important collisions
  if ((obj1->layer == GL_PLAYER && obj2->layer == GL_PROJECTILE) ||
      (obj2->layer == GL_PLAYER && obj1->layer == GL_PROJECTILE))
    return;

  // Set wich pointer is the asteroid
  Asteroid *asteroid = nullptr;
  GameObject2D *other = nullptr;
  if (obj1->layer == GL_ASTEROID && obj2->layer != GL_ASTEROID)
  {
    asteroid = (Asteroid *)obj1;
    other = obj2;
  }
  else if (obj2->layer == GL_ASTEROID && obj1->layer != GL_ASTEROID)
  {
    asteroid = (Asteroid *)obj2;
    other = obj1;
  }
  else
    return;

  // Erase asteroid and handle reward or punishment
  EraseGameobject(asteroid);

  if (other->layer == GL_PLAYER)
    livesnum--;
  else if ((other->layer & GL_PROJECTILE) == GL_PROJECTILE)
  {
    scorenum += 5;
    gameState->money += BASE_COIN_REWARD;
    if ((other->layer & GL_UNBREAKABLE) == GL_UNBREAKABLE)
      return;
    EraseGameobject(other);
  }
}

#pragma endregion

#pragma region I/O Methods

// IU
// Player
// Background images

void Gameplay::Load(const json &in)
{
  // NOTE: It would be ideal to have a more generic way to load the canvas, but for now, we will do it manually.
  for (const auto &obj : in["Canvas"])
  {
    float x = obj.value("x", 0.0f);
    float y = obj.value("y", 0.0f);
    float w = obj.value("width", 0.0f);
    float h = obj.value("height", 0.0f);
    if (obj.value("Type", std::string()) == "PlainText")
    {
      int size = obj.value("FontSize", 0);
      string text = obj.value("Text", std::string());
      if (obj.value("Name", std::string()) == "Score")
      {
        canvas.AddPlainText(x, y, w, h, size, text, &scorenum);
      }
      else if (obj.value("Name", std::string()) == "Lives")
      {
        canvas.AddPlainText(x, y, w, h, size, text, &livesnum);
      }
      else if (obj.value("Name", std::string()) == "Money")
      {
        canvas.AddPlainText(x, y, w, h, size, text, &gameState->money);
      }
    }
  }
}

#pragma endregion

#pragma region Gameplay private methods

void Gameplay::FireProjectile()
{
  Vector2 forw = player->GetForward();
  Vector2 apex = Vector2{forw.x * 50 + centerposition.x, forw.y * 50 + centerposition.y};
  if (upgradeTimers[0] + upgradeTimers[1] == -2) // No upgrades active, single shot
  {
    // Single shot
    Projectile *posiblePro = new Projectile(apex, forw);
    if (!AddGameObject(posiblePro))
      delete posiblePro;
  }
  else if (upgradeTimers[1] <= 0 && upgradeTimers[0] > 0) // Double shot upgrade
  {
    // Create two projectiles with a slight offset difference
    float offset = 0.4f; // Adjust the angle offset as needed
    Vector2 up = player->GetUp();
    Vector2 forw1 = forw + up * offset;
    Vector2 forw2 = forw - up * offset;
    Vector2 apex1 = Vector2{forw1.x * 50 + centerposition.x + up.x * offset, forw1.y * 50 + centerposition.y + up.y * offset};
    Vector2 apex2 = Vector2{forw2.x * 50 + centerposition.x - up.x * offset, forw2.y * 50 + centerposition.y - up.y * offset};

    Projectile *posiblePro1 = new Projectile(apex1, forw);
    if (!AddGameObject(posiblePro1))
      delete posiblePro1;

    Projectile *posiblePro2 = new Projectile(apex2, forw);
    if (!AddGameObject(posiblePro2))
      delete posiblePro2;
  }
  else if (upgradeTimers[1] > 0 && laser == nullptr)
  {
    laser = new Laser(player->GetTransform(), (GetScreenWidth() / 2) * 1.5f, 5);
    if (!AddGameObject(laser))
    {
      delete laser;
      laser = nullptr;
    }
  }
}

void Gameplay::CreateRandomAsteroid(float screenWidth, float screenHeight,
                                    float minDistance)
{
  Vector2 position;

  // Generate until find a enough far position
  // from the center.
  do
  {
    position = {static_cast<float>(rand() % static_cast<int>(screenWidth)),
                static_cast<float>(rand() % static_cast<int>(screenHeight))};
  } while (Vector2Distance(position, centerposition) < minDistance);

  float radius = ASTEROID_MIN_SIZE + static_cast<float>(rand() % ASTEROID_MAX_VARIATION);
  float speed = rand() % 5;

  // Add the object if posible
  Asteroid *posibleAst = new Asteroid(speed, position, {radius, radius});
  if (!AddGameObject(posibleAst))
    delete posibleAst;
}

#pragma endregion