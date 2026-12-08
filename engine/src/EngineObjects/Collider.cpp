#include "EngineObjects/Collider.h"

bool ShapeCollider::isColliding(Vector2 p)
{
    switch (form)
    {
    case C_RECTANGLE:
        return CheckCollisionPointRec(p, Rectangle{points[0]->x, points[0]->y, points[1]->x, points[1]->y});
    case C_CIRCLE:
        return CheckCollisionPointCircle(p, *points[0], points[1]->x);
    case C_LINE:
        return CheckCollisionPointLine(p, *points[0], *points[1], 1);
    case C_CUSTOM:
        return CheckCollisionPointPoly(p, *points.data(), points.size());
    default:
        break;
    }
}

bool ShapeCollider::isColliding(Vector2 p1, Vector2 p2)
{
    // TODO:
    return false;
}

bool ShapeCollider::isColliding(Collider2D *otherC)
{
    ShapeCollider *other = (ShapeCollider *)otherC;
    vector<Vector2 *> otherPoints = other->points;
    switch (form)
    {
    case C_RECTANGLE:
        if (other->form == C_RECTANGLE)
            return CheckCollisionRecs(Rectangle{points[0]->x, points[0]->y, points[1]->x, points[1]->y},
                                      Rectangle{otherPoints[0]->x, otherPoints[0]->y, otherPoints[1]->x, otherPoints[1]->y});
        else if (other->form == C_CIRCLE)
            return CheckCollisionCircleRec(*otherPoints[0], otherPoints[1]->x,
                                           Rectangle{points[0]->x, points[0]->y, points[1]->x, points[1]->y});
    case C_CIRCLE:
        if (other->form == C_RECTANGLE)
            return CheckCollisionCircleRec(*points[0], points[1]->x,
                                           Rectangle{otherPoints[0]->x, otherPoints[0]->y, otherPoints[1]->x, otherPoints[1]->y});
        else if (other->form == C_CIRCLE)
            return CheckCollisionCircles(*points[0], points[1]->x, *otherPoints[0], otherPoints[1]->x);
    case C_LINE:
        if (other->form == C_LINE)
            return CheckCollisionLines(*points[0], *points[1], *otherPoints[0], *otherPoints[1], nullptr);
        else if (other->form == C_CIRCLE)
            // A circle is a point with a radius, so we can check if the line collides with the circle by checking
            // if the point of the circle is within the line's threshold.
            //ERROR: The second point is never defined. It should be defined in the function, collider from render.
            return CheckCollisionPointLine(*otherPoints[0], *points[0], *points[1], otherPoints[1]->x);
        //TODO: Where to start: https://claude.ai/chat/f3b3e5b4-2d94-4095-8dda-949c9f7ab7f7 else if (other->form == C_RECTANGLE){}
        break;
    default:
        break;
    }
    return false;
}