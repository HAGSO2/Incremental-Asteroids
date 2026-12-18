#include "EngineObjects/UI.h"

#pragma region Comun
UI::UI() {};

UIElement::UIElement(float x, float y, float width, float height) : area(Rectangle{x, y, width, height}), center(Vector2{x + width / 2, y + height / 2}) {};

void UI::AddButton(float x, float y, float width, float height, int fontsize, const char *s, Color c, void (*Func)(void *), void *ptr)
{
    elements.push_back(new Button(x, y, width, height, fontsize, s, c, Func, ptr));
};

void UI::AddImageButton(float x, float y, float width, float height, const char *imagePath, void (*Func)(void *), void *ptr)
{
    elements.push_back(new ImageButton(x, y, width, height, imagePath, Func, ptr));
};

void UI::AddTextBox(float x, float y, float width, float height, string &reftxt)
{
    elements.push_back(new TextBox(x, y, width, height, reftxt));
};

void UI::AddPlainText(float x, float y, float width, float height, int size, string texto, int *numref)
{
    elements.push_back(new PlainText(x, y, width, height, size, texto, numref));
};

void UI::AddArcCircle(float x, float y, float width, float height, double &val, float t, float r, Color c)
{
    elements.push_back(new ArcCircle(x, y, width, height, val, t, r, c));
};

bool UIElement::IsInside(Vector2 mouseButton) { return CheckCollisionPointRec(mouseButton, area); }

void UI::Init()
{
    for (int i = 0; i < elements.size(); i++)
    {
        elements[i]->Init();
    }
}

void UI::Draw()
{
    for (int i = 0; i < elements.size(); i++)
    {
        elements[i]->Draw();
    }
};

void UI::Unload()
{
    for (int i = 0; i < elements.size(); i++)
    {
        elements[i]->Unload();
    }
}

void UI::UpdateScreen(Vector2 mouseposition)
{
    int i = 0;
    // TraceLog(LOG_ALL,"Comprobando...");
    while (i < elements.size() && !elements[i]->IsInside(mouseposition))
    {
        elements[i]->SetOut();
        i++;
    }
    if (i < elements.size())
    {
        elements[i]->UpdateScreen(mouseposition);
        i++;
    }
    while (i < elements.size())
    {
        elements[i]->SetOut();
        i++;
    }
};

void UI::UpdateKeyboard(KeyboardKey k)
{
    for (int i = 0; i < elements.size(); i++)
    {
        elements[i]->UpdateKeyboard(k);
    };
};

void UI::Fire()
{
    for (int i = 0; i < elements.size(); i++)
    {
        elements[i]->Fire();
    }
};

#pragma endregion

CallBack::CallBack(void (*Func)(void *), void *miptrs) : ClickFunk{Func}, ptr{miptrs} {};

#pragma region Botón

Button::Button(float x, float y, float width, float height, int fontsize, const char *s, Color c, void (*Func)(void *), void *miptr) : UIElement(x, y, width, height), texto{s}, color{c}, fontsize{fontsize}, callback{CallBack(Func, miptr)}
{
    // ClickFunk = Func;
    // ptr = miptr;
}

void Button::Draw()
{
    DrawRectangleRec(area, color);
    DrawText(texto, area.x, area.y, fontsize, BLACK);
};

void Button::UpdateScreen(Vector2 p)
{
    callback.Execute();
    WaitTime(0.1f);
}

#pragma endregion

#pragma region ImageButton

ImageButton::ImageButton(float x, float y, float width, float height, const char *imagePath, void (*Func)(void *), void *miptr) : UIElement(x, y, width, height), imagePath{imagePath}, callback{CallBack(Func, miptr)}
{
}

void ImageButton::Init()
{
    Image img = LoadImage(imagePath);
    texture = LoadTextureFromImage(img);
    UnloadImage(img);
}

void ImageButton::Draw()
{
    // TODO: Be able to draw the image button with adaptable size
    DrawTexture(texture, area.x, area.y, WHITE);
};

void ImageButton::Unload()
{
    UnloadTexture(texture);
}

void ImageButton::UpdateScreen(Vector2 p)
{
    callback.Execute();
    WaitTime(0.1f);
}

#pragma endregion

#pragma region PlainText

PlainText::PlainText(float x, float y, float width, float height, int size, string texto, int *numref) : UIElement(x, y, width, height), texto{texto}, numero{numref}, size{size} {};

void PlainText::Draw()
{
    if (numero != nullptr)
    {
        buffer = texto + to_string(*numero);
        DrawText(buffer.c_str(), area.x, area.y, size, BLACK);
    }
    else
    {
        DrawText(texto.c_str(), area.x, area.y, size, BLACK);
    }
}

#pragma endregion

#pragma region TextBox

TextBox::TextBox(float x, float y, float width, float height, string &reftxt) : UIElement(x, y, width, height), seleccionado{false}, texto{reftxt} {};

void TextBox::Draw()
{
    if (!seleccionado)
        DrawRectangleRec(area, NO_SELECCIONADO);
    else
        DrawRectangleRec(area, SELECCIONADO);
    DrawText(texto.c_str(), area.x, area.y, 12, BLACK);
};

void TextBox::UpdateScreen(Vector2 mouseposition)
{
    seleccionado = true;
}

void TextBox::UpdateKeyboard(KeyboardKey k)
{
    // bool shift = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);
    if (seleccionado && ((KEY_A <= k && k <= KEY_Z) ||
                         (KEY_ZERO <= k && KEY_NINE <= k) ||
                         (KEY_KP_0 <= k && k <= KEY_KP_9)))
    {
        // TraceLog(LOG_ALL,"%d",(int)k);
        if (k > 320 && k < 329)
        {
            texto.push_back((char)k - 272);
        }
        else
        {
            texto.push_back((char)k);
        }
    }
}

#pragma endregion

#pragma region ArcCircle

ArcCircle::ArcCircle(float x, float y, float width, float height, double &val, float t, float r, Color c) : UIElement(x, y, width, height), value(val), top(t), radius(r), color(c)
{
}

void ArcCircle::Draw()
{
    float finalAngle = (value / top) * 360;
    DrawCircleSector(center, radius, 0, finalAngle, 15, color);
}

#pragma endregion