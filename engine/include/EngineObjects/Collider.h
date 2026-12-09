#pragma once
#include <vector>
#include <raylib.h>

using namespace std;

class Collider2D
{
public:
    virtual ~Collider2D() = default;
    virtual bool isColliding(Vector2 p) = 0;
    virtual bool isColliding(Vector2 p1, Vector2 p2) = 0;
    virtual bool isColliding(Collider2D *other) = 0;
};

enum ShapeColliderType
{
    C_RECTANGLE = 0,
    C_CIRCLE = 1,
    C_LINE = 2,
    C_CUSTOM = 3
};

class GameObject2D;

class ShapeCollider : public Collider2D
{
    GameObject2D* father;
    ShapeColliderType form;
    vector<Vector2 *> points;

public:
    ShapeCollider(ShapeColliderType form, vector<Vector2 *> points, GameObject2D* f) : form(form), points(points), father(f) {};
    // Points are expected to be destroyed outside of the collider, as they are not owned by the collider.
    ~ShapeCollider() = default;
    bool isColliding(Vector2 p) override;
    bool isColliding(Vector2 p1, Vector2 p2) override;
    bool isColliding(Collider2D *other) override;
};