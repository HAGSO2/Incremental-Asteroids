#include "EngineObjects/MultiTexture.h"

MultiTexture::MultiTexture(std::string asset, Color c, Vector2 position, float rotation, Vector2 scale) : AssetImage(asset), color(c), transform(new Transform2D(position, rotation, scale)), hyerachialTransform(0), offset{0, 0}, rep{0, 0}, alpha(1)
{
}

MultiTexture::MultiTexture(std::string asset, Color c, Transform2D *t) : AssetImage(asset), color(c), transform(t), hyerachialTransform(1), offset{0, 0}, rep{0, 0}, alpha(1)
{
}

MultiTexture::~MultiTexture()
{
    if (!hyerachialTransform)
        delete transform;
    transform = nullptr;
}

void MultiTexture::Initialize(int screen[2])
{

    Image aux = LoadImage(AssetImage.c_str());
    texture = LoadTextureFromImage(aux);
    UnloadImage(aux);

    rep[0] = static_cast<int>(ceilf(screen[0] / (float)texture.width)) + 2;
    rep[1] = static_cast<int>(ceilf(screen[1] / (float)texture.height)) + 2;
}

void MultiTexture::Draw()
{
    int w = texture.width;
    int h = texture.height;

    float ox = fmodf(fmodf(offset.x, w) + w, w);
    float oy = fmodf(fmodf(offset.y, h) + h, h);

    for (int i = 0; i < rep[0]; i++)
    {
        for (int j = 0; j < rep[1]; j++)
        {
            Vector2 finalPosition = transform->position;
            finalPosition.x += (i - 1) * w + ox;
            finalPosition.y += (j - 1) * h + oy;
            DrawTextureEx(texture, finalPosition, transform->rotation, transform->scale.x, Fade(color, alpha));
        }
    }
}

void MultiTexture::Update(double deltaTime)
{
    // fmodf deja el valor en (-w, w) con el signo de la velocidad
    offset.x = fmodf(offset.x + deltaTime * speed, texture.width);
    offset.y = fmodf(offset.y + deltaTime * speed, texture.height);
}

void MultiTexture::Unload()
{
    UnloadTexture(texture);
}