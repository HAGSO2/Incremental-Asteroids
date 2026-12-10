#include "ProgramFlow/Scene.h"

Scene::Scene(GameScreen gs)
    : actualScreen(gs), finishScreen(UNKNOWN), canvas(UI()), music({0}), hasMusic(true), InputInfo({}),
      objectSystemType(OS_NONE), objectSystem(nullptr), ISerializable(GetScenePath(gs))
{
  canvas = UI();
}
Scene::Scene(GameScreen gs, Music m)
    : actualScreen(gs), finishScreen(UNKNOWN), canvas(UI()), music(m), hasMusic(true), InputInfo({}),
      objectSystemType(OS_NONE), objectSystem(nullptr), ISerializable(GetScenePath(gs))
{
  canvas = UI();
}
Scene::Scene(GameScreen gs, ObjectSystemType collisionSystem, Music m, int layers, vector<uint32_t> mask)
    : actualScreen(gs), finishScreen(UNKNOWN), canvas(UI()), music(m), hasMusic(true), InputInfo({}),
      objectSystemType(collisionSystem), ISerializable(GetScenePath(gs))
{
  switch (objectSystemType)
  {
  case OS_SIMPLE:
    objectSystem = new SimpleCollisionSystem(
        [this](GameObject2D *obj1, GameObject2D *obj2)
        {
          OnCollision(obj1, obj2);
        });
    break;
  case OS_BY_LAYERS:
    objectSystem = new LayeredCollisionSystem(layers, mask,
                                              [this](GameObject2D *obj1, GameObject2D *obj2)
                                              {
                                                OnCollision(obj1, obj2);
                                              });
    break;

  default:
    break;
  }
  canvas = UI();
}

Scene::~Scene()
{
  if (objectSystem != nullptr)
    delete objectSystem;
}

void Scene::InitScene()
{
  finishScreen = UNKNOWN;
  if (hasMusic)
  {
    SetMusicVolume(music, 0.8f);
    PlayMusicStream(music);
  }
  // Each time a scene is loaded it is created a new object system
  //  as every time the scene is unloaded, the sistem is deleted

  canvas.Init();
  if (objectSystem != nullptr)
    objectSystem->Init();
}

void Scene::ManageInterruptions()
{
  // Seeks for mouse pressed
  if (IsMouseButtonDown(0))
  {
    InputInfo.mousePosition = GetMousePosition();
    // Handle mouse click events here (e.g., check if buttons are clicked)
    canvas.UpdateScreen(InputInfo.mousePosition);
    OnMouseDown();
  }

  // Seek for keys released
  for (int i = 0; i < InputInfo.keyChanges.size(); i++)
  {
    int key = InputInfo.keyChanges[i];
    if (IsKeyUp(key))
    {
      InputInfo.keyboard[key] = 0;
      OnKeyUp((KeyboardKey)key);
    }
  }

  // Seek for keys down
  int key = -1;
  while (key != 0)
  {
    key = GetKeyPressed();
    InputInfo.AddKey(key);
    OnKeyPressed((KeyboardKey)key);
  }
};

void Scene::UpdateScreen(double deltaTime)
{
  if (hasMusic)
  {
    UpdateMusicStream(music);
  };
  ManageInterruptions();
  if (objectSystem != nullptr)
  {
    objectSystem->UpdateObjects(deltaTime);
    objectSystem->update();
  }
};

void Scene::DrawScreen()
{
  // Draw all objects of scene
  if (objectSystem != nullptr)
  {
    objectSystem->DrawObjects();
  }

  // Draw canvas
  canvas.Draw();
}

void Scene::UnloadScreen()
{
  // TODO: It is correct that a Scene has to be dumped at unload.
  // DumpToFile();
  // delete objectSystem;
  objectSystem->UnloadObjects();
  canvas.Unload();
}

string Scene::GetScenePath(GameScreen sc)
{
  switch (sc)
  {
  case LOGO:
    return "assets/data/Scenes/logo.json";
  case TITTLE:
    return "assets/data/Scenes/tittle.json";
  case GAMEPLAY:
    return "assets/data/Scenes/gameplay.json";
  case UPGRADES:
    return "assets/data/Scenes/upgrades.json";
  case GAMEOVER:
    return "assets/data/Scenes/gameover.json";
  default:
    return "assets/data/Scenes/unknown.json";
  };
}
