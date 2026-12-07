#pragma once
#include <raylib.h>
#include <vector>
#include <string>
#include <cmath>

#include "EngineObjects/Transform2D.h"

using namespace std;

class Renderer
{
public:
    virtual ~Renderer() = default;
    virtual void DrawObject(Transform2D *object) = 0;
    virtual void UpdateObject(Transform2D *object) = 0;
    virtual void UnloadObject() = 0;
    virtual void DestroyObject() = 0;

    virtual vector<Vector2 *> RellevantVertices() = 0;
};

enum ShapeForm
{
    SR_TRIANGLE = 0,
    S_TRIANGLE = 1,
    SR_SQUARE = 2,
    S_SQUARE = 3,
    S_CIRCLE = 4,
    S_LINE = 5,
    S_CUSTOM = 6
};

class Shape2D : public Renderer
{
    Color color;

protected:
    ShapeForm form;
    // With {0,0} as center position
    vector<Vector2> localVertices;
    // With the world position as center position
    vector<Vector2> worldVertices;

public:
    /*
     * @brief Constructor for Regular Polygon (e.g., TRIANGLE, SQUARE, CIRCLE)
     * @param form: The shape form (e.g., TRIANGLE, SQUARE, CIRCLE)
     * @param c: The color of the shape
     * @param radius: The radius of the shape (distance from the center to a vertex)
     * The shape will be drawn with the center position as the origin (0,0) and will be scaled and rotated according to the transform.
     */
    Shape2D(ShapeForm form, Color c, float radius);
    /*
     * @brief Constructor for TRIANGLE
     * @param p1: The first point of the triangle, relative to the center position (0,0)
     * @param p2: The second point of the triangle, relative to the center position (0,0)
     * @param p3: The third point of the triangle, relative to the center position (0,0)
     * @param c: The color of the triangle
     * The triangle will be drawn with the center position as the origin (0,0) and will be scaled and rotated according to the transform.
     */
    Shape2D(Vector2 p1, Vector2 p2, Vector2 p3, Color c); // Constructor for TRIANGLE
    /*
     * @brief Constructor for SQUARE (shape is defined by the transform)
     * @param c: The color of the square
     * The square will be drawn with the center position as the origin (0,0) and will be scaled and rotated according to the transform.
     */
    Shape2D(Color c);
    /*
     * @brief Constructor for LINE:
     * @param p2: The second point of the line, relative to the center position (0,0)
     * The line will be drawn from the center position (0,0) to the point p2 taking in account the transform position and rotation.
     * @param c: The color of the line
     */
    Shape2D(Vector2 p2, Color c);
    Shape2D(vector<Vector2> v, Color c); // Constructor for CUSTOM shape
    ~Shape2D() override { DestroyObject(); };
    void DrawObject(Transform2D *object) override;
    void UpdateObject(Transform2D *object) override;
    void UnloadObject() override {};
    void DestroyObject() override
    {
        localVertices.clear();
        worldVertices.clear();
    }

    vector<Vector2 *> RellevantVertices() override
    {
        vector<Vector2 *> points = vector<Vector2 *>(worldVertices.size());
        for (int i = 0; i < worldVertices.size(); i++)
        {
            points[i] = &worldVertices[i];
        }
        return points;
    };
};

class Shape2DLined : public Shape2D
{
    Color lineColor;
    float lineSize;

public:
    Shape2DLined(ShapeForm form, Color c, float radius, Color linec, float linel);       // Constructor for Regular Polygon (e.g., TRIANGLE)
    Shape2DLined(Vector2 p1, Vector2 p2, Vector2 p3, Color c, Color linec, float linel); // Constructor for TRIANGLE
    Shape2DLined(Color c, Color linec, float linel);                                     // Constructor for SQUARE
    Shape2DLined(vector<Vector2> v, Color c, Color linec, float linel);                  // Constructor for CUSTOM shape

    void DrawObject(Transform2D *object) override;
};

class TextShape : public Shape2D
{
    string &text;
    int fontSize;
    Color color;

public:
    TextShape(ShapeForm form, Color c, float radius, string &txt, int fSize, Color tColor);       // Constructor for Regular Polygon (e.g., TRIANGLE)
    TextShape(Vector2 p1, Vector2 p2, Vector2 p3, Color c, string &txt, int fSize, Color tColor); // Constructor for TRIANGLE
    TextShape(Color c, string &txt, int fSize, Color tColor);                                     // Constructor for SQUARE
    TextShape(vector<Vector2> v, Color c, string &txt, int fSize, Color tColor);                  // Constructor for CUSTOM shape

    void DrawObject(Transform2D *object) override;
};