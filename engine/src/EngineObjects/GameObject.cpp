#include "EngineObjects/GameObject.h"

void GameObject2D::AddCollider2D(ShapeColliderType type,
                                 vector<Vector2 *>
                                     otherPoints)
{
  if (type != C_CUSTOM)
  {
    vector<Vector2 *> points = vector<Vector2 *>(2);
    points[0] = &transform->position;
    points[1] = &transform->scale;
    collider = new ShapeCollider(type, points,this);
    return;
  }
  collider = new ShapeCollider(type, otherPoints,this);
};

GameObject2D::~GameObject2D()
{
  //TraceLog(LOG_DEBUG, "Deleting collider");
  if (collider != nullptr){
    delete collider;
    collider = nullptr;
  }
  //TraceLog(LOG_DEBUG, "Deleting renderer");
  if (renderer != nullptr){
    delete renderer;
    renderer = nullptr;
  }
  if (hyerachialTransform == 0)
  {
    //TraceLog(LOG_DEBUG, "Deleting transform");
    delete transform;
  }
  else{
    //TraceLog(LOG_DEBUG, "Not deleting transform because it has a parent");
    transform = nullptr;
  }
};

bool GameObject2D::IsColliding(GameObject2D *other)
{
  return collider->isColliding(other->collider);
};