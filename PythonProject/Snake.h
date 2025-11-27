#pragma once

namespace PythonProject {

    using namespace System;
    using namespace System::Collections::Generic;
    using namespace System::Drawing;

    public enum class Direction {
        Up,
        Down,
        Left,
        Right
    };

    public ref class Snake
    {
    public:
        property List<Point>^ Body;
        property int Score;
        property Direction CurrentDirection;

        Snake(Point startPosition)
        {
            Body = gcnew List<Point>();
            Body->Add(startPosition);
            Score = 0;
            CurrentDirection = Direction::Right;
        }

        void Move()
        {
            Point newHead = Body[0];

            switch (CurrentDirection)
            {
            case Direction::Up:
                newHead.Y -= 10;
                break;
            case Direction::Down:
                newHead.Y += 10;
                break;
            case Direction::Left:
                newHead.X -= 10;
                break;
            case Direction::Right:
                newHead.X += 10;
                break;
            }

            // Вставляем новую голову
            Body->Insert(0, newHead);

            // Удаляем хвост (если не нужно расти)
            if (Body->Count > 1)
            {
                Body->RemoveAt(Body->Count - 1);
            }
        }

        void ChangeDirection(Direction newDirection)
        {
            // Запрещаем движение в противоположном направлении
            if ((CurrentDirection == Direction::Up && newDirection == Direction::Down) ||
                (CurrentDirection == Direction::Down && newDirection == Direction::Up) ||
                (CurrentDirection == Direction::Left && newDirection == Direction::Right) ||
                (CurrentDirection == Direction::Right && newDirection == Direction::Left))
            {
                return;
            }

            CurrentDirection = newDirection;
        }

        void Grow()
        {
            // При добавлении очков просто увеличиваем счёт
            // Тело будет расти автоматически при следующем движении
            Score += 10;
        }
    };
}