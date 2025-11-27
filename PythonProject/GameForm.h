#pragma once
#include "Snake.h"
#include "GameSettings.h"

namespace PythonProject {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    public ref class Food
    {
    public:
        property Point Position;
        property bool IsActive;
        property int Lifetime;
        property int MaxLifetime;

        Food(Point pos)
        {
            Position = pos;
            IsActive = true;
            MaxLifetime = 30;
            Lifetime = MaxLifetime;
        }

        void Update()
        {
            if (IsActive)
            {
                Lifetime--;
                if (Lifetime <= 0)
                {
                    IsActive = false;
                }
            }
        }

        String^ GetFreshnessText()
        {
            float freshness = (float)Lifetime / (float)MaxLifetime;
            if (freshness > 0.7f) return "свежий";
            else if (freshness > 0.4f) return "нормальный";
            else if (freshness > 0.1f) return "порттящийся";
            else return "испорченный";
        }

        Color GetColor()
        {
            float freshness = (float)Lifetime / (float)MaxLifetime;
            if (freshness > 0.7f) return Color::Red;           // Свежий - красный
            else if (freshness > 0.4f) return Color::Orange;   // Нормальный - оранжевый
            else if (freshness > 0.1f) return Color::Yellow;   // Порттящийся - желтый
            else return Color::Brown;                          // Испорченный - коричневый
        }

        int GetPoints()
        {
            float freshness = (float)Lifetime / (float)MaxLifetime;
            if (freshness > 0.7f) return 20;
            else if (freshness > 0.4f) return 15;
            else if (freshness > 0.1f) return 10;
            else return 5;
        }
    };

    public ref class GameForm : public Form
    {
    public:
        GameForm();
        

    protected:
        property System::Windows::Forms::CreateParams^ CreateParams
        {
            virtual System::Windows::Forms::CreateParams^ get() override
            {
                System::Windows::Forms::CreateParams^ cp = Form::CreateParams;
                cp->ExStyle |= 0x02000000; // WS_EX_COMPOSITED
                return cp;
            }
        }

    private:
        int gameRounds;
        int botsCount;
        bool isQuickGame;
        GameSettings^ settings;
        Timer^ gameTimer;
        Random^ random;
        bool isPaused;
        Label^ scoreLabel;
        Snake^ playerSnake;
        Food^ currentFood;
        List<Point>^ walls;  // Добавьте это поле если его нет

        void InitializeComponent();
        void InitializeWalls();           // Добавьте эту декларацию
        void StartGame();
        void SpawnFood();
        void UpdateFoods();
        void UpdateFoodInfo();            // Добавьте эту декларацию
        void HandleFoodCollision();       // Добавьте эту декларацию
        void DrawSnake(Graphics^ g);      // Добавьте эту декларацию
        void DrawFood(Graphics^ g);       // Добавьте эту декларацию
        void DrawWalls(Graphics^ g);      // Добавьте эту декларацию
        void GameTimer_Tick(System::Object^ sender, System::EventArgs^ e);
        void GameForm_KeyDown(System::Object^ sender, KeyEventArgs^ e);
        void GameForm_Paint(System::Object^ sender, PaintEventArgs^ e);
        bool CheckWallCollision();
        bool CheckSelfCollision();
    };
}