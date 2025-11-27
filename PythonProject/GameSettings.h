#pragma once

namespace PythonProject {

    using namespace System;
    using namespace System::Drawing;

    public ref class GameSettings
    {
    public:
        property int FieldWidth;
        property int FieldHeight;
        property int SnakeSpeed;
        property Color PlayerColor;

        GameSettings()
        {
            FieldWidth = 500;  // Уменьшим для лучшего отображения
            FieldHeight = 500; // Увеличим высоту для интерфейса
            SnakeSpeed = 100;
            PlayerColor = Color::Green;
        }
    };
}