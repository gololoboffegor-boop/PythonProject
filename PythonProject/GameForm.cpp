#include "GameForm.h"

using namespace PythonProject;

GameForm::GameForm()
{
    settings = gcnew GameSettings();
    gameTimer = gcnew Timer();
    random = gcnew Random();
    isPaused = false;
    InitializeComponent();
    StartGame();
}

void GameForm::InitializeComponent()
{
    // Размер окна = размеру игрового поля + отступы для интерфейса
    int interfaceHeight = 80; // Высота панели с информацией
    this->Size = Drawing::Size(settings->FieldWidth, settings->FieldHeight + interfaceHeight);
    this->Text = L"Змейка - Игра";
    this->StartPosition = FormStartPosition::CenterScreen;
    this->BackColor = Color::White;
    this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
    // Включение двойной буферизации
    this->DoubleBuffered = true;
    this->SetStyle(ControlStyles::AllPaintingInWmPaint |
        ControlStyles::UserPaint |
        ControlStyles::DoubleBuffer, true);

    // Инициализируем стены
    walls = gcnew List<Point>();
    InitializeWalls();

    // Метка для счёта
    scoreLabel = gcnew Label();
    scoreLabel->Text = L"Счёт: 0";
    scoreLabel->Size = Drawing::Size(200, 20);
    scoreLabel->Location = Point(10, 10);
    scoreLabel->Font = gcnew Drawing::Font("Arial", 12, FontStyle::Bold);
    scoreLabel->ForeColor = Color::Blue;
    this->Controls->Add(scoreLabel);

    // Метка для состояния фрукта
    Label^ foodStateLabel = gcnew Label();
    foodStateLabel->Name = L"foodStateLabel";
    foodStateLabel->Text = L"Фрукт: свежий";
    foodStateLabel->Size = Drawing::Size(200, 20);
    foodStateLabel->Location = Point(10, 35);
    foodStateLabel->Font = gcnew Drawing::Font("Arial", 10);
    foodStateLabel->ForeColor = Color::DarkGreen;
    this->Controls->Add(foodStateLabel);

    // Метка для оставшегося времени фрукта
    Label^ foodTimeLabel = gcnew Label();
    foodTimeLabel->Name = L"foodTimeLabel";
    foodTimeLabel->Text = L"Время: 100%";
    foodTimeLabel->Size = Drawing::Size(200, 20);
    foodTimeLabel->Location = Point(10, 55);
    foodTimeLabel->Font = gcnew Drawing::Font("Arial", 9);
    foodTimeLabel->ForeColor = Color::DarkBlue;
    this->Controls->Add(foodTimeLabel);

    gameTimer->Interval = settings->SnakeSpeed;
    gameTimer->Tick += gcnew EventHandler(this, &GameForm::GameTimer_Tick);
    this->KeyDown += gcnew KeyEventHandler(this, &GameForm::GameForm_KeyDown);
    this->Paint += gcnew PaintEventHandler(this, &GameForm::GameForm_Paint);
}

void GameForm::InitializeWalls()
{
    walls->Clear();

    int cellSize = 10;
    int cellsX = settings->FieldWidth / cellSize;
    int cellsY = settings->FieldHeight / cellSize;
    int fieldTop = 80; // Начало игрового поля (ниже интерфейса)

    // Верхняя стена
    for (int x = 0; x < cellsX; x++)
    {
        walls->Add(Point(x * cellSize, fieldTop));
    }

    // Нижняя стена
    for (int x = 0; x < cellsX; x++)
    {
        walls->Add(Point(x * cellSize, fieldTop + (cellsY - 5) * cellSize));
    }

    // Левая стена
    for (int y = 0; y < cellsY; y++)
    {
        walls->Add(Point(0, fieldTop + y * cellSize));
    }

    // Правая стена
    for (int y = 0; y < cellsY; y++)
    {
        walls->Add(Point((cellsX - 2) * cellSize, fieldTop + y * cellSize));
    }
}

void GameForm::StartGame()
{
    int cellSize = 10;
    int cellsX = settings->FieldWidth / cellSize;
    int cellsY = settings->FieldHeight / cellSize;

    // Стартовая позиция точно по центру клетки
    Point startPos = Point((cellsX / 2) * cellSize, 80 + (cellsY / 2) * cellSize);
    playerSnake = gcnew Snake(startPos);
    SpawnFood();
    gameTimer->Start();
}

void GameForm::SpawnFood()
{
    Point foodPos;
    bool validPosition = false;
    int cellSize = 10;
    int cellsX = settings->FieldWidth / cellSize;
    int cellsY = settings->FieldHeight / cellSize;

    while (!validPosition)
    {
        // Генерируем позиции точно по клеткам
        int cellX = random->Next(1, cellsX - 1); // Не на стенах
        int cellY = random->Next(1, cellsY - 1);
        foodPos = Point(cellX * cellSize, 80 + cellY * cellSize);

        validPosition = true;

        // Проверяем столкновения...
        for each(Point wall in walls)
        {
            if (foodPos == wall)
            {
                validPosition = false;
                break;
            }
        }

        if (validPosition)
        {
            for each(Point segment in playerSnake->Body)
            {
                if (foodPos == segment)
                {
                    validPosition = false;
                    break;
                }
            }
        }
    }

    currentFood = gcnew Food(foodPos);
}

void GameForm::UpdateFoods()
{
    currentFood->Update();

    if (!currentFood->IsActive)
    {
        SpawnFood();
    }
}
// Вынесите обновление информации о еде в отдельный метод
void GameForm::UpdateFoodInfo()
{
    Label^ foodStateLabel = safe_cast<Label^>(this->Controls["foodStateLabel"]);
    Label^ foodTimeLabel = safe_cast<Label^>(this->Controls["foodTimeLabel"]);

    if (currentFood->IsActive)
    {
        int percent = (int)((float)currentFood->Lifetime / (float)currentFood->MaxLifetime * 100);
        foodStateLabel->Text = L"Фрукт: " + currentFood->GetFreshnessText();
        foodTimeLabel->Text = L"Время: " + percent + "%";

        if (percent > 70) foodStateLabel->ForeColor = Color::DarkGreen;
        else if (percent > 40) foodStateLabel->ForeColor = Color::Orange;
        else if (percent > 10) foodStateLabel->ForeColor = Color::Red;
        else foodStateLabel->ForeColor = Color::DarkRed;
    }
}

// Вынесите обработку столкновения с едой в отдельный метод
void GameForm::HandleFoodCollision()
{
    int points = currentFood->GetPoints();
    playerSnake->Score += points;

    String^ pointsText = L"+ " + points + " очков!";
    if (points == 20) pointsText = L"★ " + pointsText + " ★";

    scoreLabel->Text = L"Счёт: " + playerSnake->Score + " " + pointsText;

    // Увеличиваем змейку
    playerSnake->Body->Add(Point(-10, -10));

    SpawnFood();
}

void GameForm::GameTimer_Tick(System::Object^ sender, System::EventArgs^ e)
{
    if (isPaused) return;

    playerSnake->Move();
    UpdateFoods();

    // Обновляем информацию о фрукте
    UpdateFoodInfo();

    if (CheckWallCollision() || CheckSelfCollision())
    {
        gameTimer->Stop();
        String^ collisionType = CheckWallCollision() ? "стену" : "саму себя";
        MessageBox::Show("Игра окончена! Вы врезались в " + collisionType + ".\nСчёт: " + playerSnake->Score, "Конец игры");
        this->Close();
        return;
    }

    if (currentFood->IsActive && playerSnake->Body[0] == currentFood->Position)
    {
        HandleFoodCollision();
    }

    // Перерисовываем только если действительно нужно
    this->Invalidate();
}

void GameForm::GameForm_KeyDown(System::Object^ sender, KeyEventArgs^ e)
{
    switch (e->KeyCode)
    {
    case Keys::W: playerSnake->ChangeDirection(Direction::Up); break;
    case Keys::S: playerSnake->ChangeDirection(Direction::Down); break;
    case Keys::A: playerSnake->ChangeDirection(Direction::Left); break;
    case Keys::D: playerSnake->ChangeDirection(Direction::Right); break;
    case Keys::Space:
        isPaused = !isPaused;
        if (isPaused)
        {
            gameTimer->Stop();
            MessageBox::Show("Игра на паузе", "Пауза");
        }
        else
        {
            gameTimer->Start();
        }
        break;
    case Keys::Escape: this->Close(); break;
    }
}
// Вынесите рисование змейки в отдельный метод
void GameForm::DrawSnake(Graphics^ g)
{
    SolidBrush^ snakeBrush = gcnew SolidBrush(settings->PlayerColor);
    Pen^ snakePen = gcnew Pen(Color::Black, 1);

    for each (Point segment in playerSnake->Body)
    {
        g->FillRectangle(snakeBrush, segment.X, segment.Y, 10, 10);
        g->DrawRectangle(snakePen, segment.X, segment.Y, 10, 10);
    }

    delete snakeBrush;
    delete snakePen;
}

// Вынесите рисование еды в отдельный метод
void GameForm::DrawFood(Graphics^ g)
{
    if (!currentFood->IsActive) return;

    SolidBrush^ foodBrush = gcnew SolidBrush(currentFood->GetColor());
    Pen^ stemPen = gcnew Pen(Color::Brown, 2);

    // Рисуем фрукт как яблоко
    g->FillEllipse(foodBrush, currentFood->Position.X, currentFood->Position.Y, 10, 10);

    // Черенок фрукта
    g->DrawLine(stemPen,
        currentFood->Position.X + 5, currentFood->Position.Y - 2,
        currentFood->Position.X + 5, currentFood->Position.Y);

    // Индикатор свежести
    float freshness = (float)currentFood->Lifetime / (float)currentFood->MaxLifetime;
    int barWidth = (int)(10 * freshness);

    Color freshnessColor;
    if (freshness > 0.7f) freshnessColor = Color::LimeGreen;
    else if (freshness > 0.4f) freshnessColor = Color::Yellow;
    else freshnessColor = Color::OrangeRed;

    SolidBrush^ freshnessBrush = gcnew SolidBrush(freshnessColor);
    g->FillRectangle(freshnessBrush, currentFood->Position.X, currentFood->Position.Y + 11, barWidth, 3);

    delete foodBrush;
    delete stemPen;
    delete freshnessBrush;
}

void GameForm::GameForm_Paint(System::Object^ sender, PaintEventArgs^ e)
{
    Graphics^ g = e->Graphics;

    // Улучшаем качество рисования
    g->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;
    g->InterpolationMode = System::Drawing::Drawing2D::InterpolationMode::HighQualityBicubic;

    // Очищаем фон
    SolidBrush^ backgroundBrush = gcnew SolidBrush(Color::LightGray);
    g->FillRectangle(backgroundBrush, 0, 0, this->Width, this->Height);
    delete backgroundBrush;

    // Рисуем игровое поле - РОВНО по границам окна
    SolidBrush^ fieldBrush = gcnew SolidBrush(Color::White);
    g->FillRectangle(fieldBrush, 0, 80, settings->FieldWidth, settings->FieldHeight);
    delete fieldBrush;

    // Рисуем стены
    DrawWalls(g);

    // Рисуем змейку
    SolidBrush^ snakeBrush = gcnew SolidBrush(settings->PlayerColor);
    Pen^ snakePen = gcnew Pen(Color::Black, 1);
    for each(Point segment in playerSnake->Body)
    {
        g->FillRectangle(snakeBrush, segment.X, segment.Y, 10, 10);
        g->DrawRectangle(snakePen, segment.X, segment.Y, 10, 10);
    }
    delete snakeBrush;
    delete snakePen;

    // Рисуем фрукт
    if (currentFood->IsActive)
    {
        SolidBrush^ foodBrush = gcnew SolidBrush(currentFood->GetColor());
        Pen^ stemPen = gcnew Pen(Color::Brown, 2);

        g->FillEllipse(foodBrush, currentFood->Position.X, currentFood->Position.Y, 10, 10);
        g->DrawLine(stemPen,
            currentFood->Position.X + 5, currentFood->Position.Y - 2,
            currentFood->Position.X + 5, currentFood->Position.Y);

        delete foodBrush;
        delete stemPen;
    }
}


void GameForm::DrawWalls(Graphics^ g)
{
    SolidBrush^ wallBrush = gcnew SolidBrush(Color::Gray);
    Pen^ wallPen = gcnew Pen(Color::DarkGray, 1);

    for each (Point wall in walls)
    {
        g->FillRectangle(wallBrush, wall.X, wall.Y, 10, 10);
        g->DrawRectangle(wallPen, wall.X, wall.Y, 10, 10);
    }

    delete wallBrush;
    delete wallPen;
}

bool GameForm::CheckWallCollision()
{
    Point head = playerSnake->Body[0];

    // Убираем проверку границ поля - теперь только стены
    // Проверяем столкновение с визуальными стенами
    for each (Point wall in walls)
    {
        if (head == wall)
        {
            return true;
        }
    }

    return false;
}

bool GameForm::CheckSelfCollision()
{
    Point head = playerSnake->Body[0];

    // Проверяем столкновение головы с телом (начиная с 1 элемента)
    for (int i = 1; i < playerSnake->Body->Count; i++)
    {
        if (head == playerSnake->Body[i])
        {
            return true;
        }
    }

    return false;
}
