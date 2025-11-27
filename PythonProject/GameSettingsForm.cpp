#include "GameSettingsForm.h"

using namespace PythonProject;

GameSettingsForm::GameSettingsForm()
{
    InitializeComponent();
}

void GameSettingsForm::InitializeComponent()
{
    this->Size = Drawing::Size(400, 400);
    this->Text = L"Настройки игры";
    this->StartPosition = FormStartPosition::CenterScreen;
    this->BackColor = Color::LightYellow;
    this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;

    // Заголовок
    Label^ titleLabel = gcnew Label();
    titleLabel->Text = L"Настройки игры";
    titleLabel->Size = Drawing::Size(300, 30);
    titleLabel->Location = Point(50, 20);
    titleLabel->Font = gcnew Drawing::Font("Arial", 16, FontStyle::Bold);
    titleLabel->ForeColor = Color::DarkOrange;
    titleLabel->TextAlign = ContentAlignment::MiddleCenter;
    this->Controls->Add(titleLabel);

    // Быстрая игра
    quickGameCheckBox = gcnew CheckBox();
    quickGameCheckBox->Text = L"Быстрая игра (1 раунд, кто дольше продержится)";
    quickGameCheckBox->Size = Drawing::Size(350, 30);
    quickGameCheckBox->Location = Point(25, 70);
    quickGameCheckBox->Font = gcnew Drawing::Font("Arial", 10);
    quickGameCheckBox->CheckedChanged += gcnew EventHandler(this, &GameSettingsForm::QuickGameCheckBox_CheckedChanged);
    this->Controls->Add(quickGameCheckBox);

    // Количество раундов
    Label^ roundsLabel = gcnew Label();
    roundsLabel->Text = L"Количество раундов:";
    roundsLabel->Size = Drawing::Size(200, 25);
    roundsLabel->Location = Point(25, 110);
    roundsLabel->Font = gcnew Drawing::Font("Arial", 10);
    this->Controls->Add(roundsLabel);

    roundsNumeric = gcnew NumericUpDown();
    roundsNumeric->Size = Drawing::Size(60, 25);
    roundsNumeric->Location = Point(250, 110);
    roundsNumeric->Minimum = 1;
    roundsNumeric->Maximum = 10;
    roundsNumeric->Value = 3;
    roundsNumeric->Font = gcnew Drawing::Font("Arial", 10);
    this->Controls->Add(roundsNumeric);

    // Количество ботов
    Label^ botsLabel = gcnew Label();
    botsLabel->Text = L"Количество ботов:";
    botsLabel->Size = Drawing::Size(200, 25);
    botsLabel->Location = Point(25, 150);
    botsLabel->Font = gcnew Drawing::Font("Arial", 10);
    this->Controls->Add(botsLabel);

    botsNumeric = gcnew NumericUpDown();
    botsNumeric->Size = Drawing::Size(60, 25);
    botsNumeric->Location = Point(250, 150);
    botsNumeric->Minimum = 0;
    botsNumeric->Maximum = 5;
    botsNumeric->Value = 1;
    botsNumeric->Font = gcnew Drawing::Font("Arial", 10);
    this->Controls->Add(botsNumeric);

    // Кнопка Начать игру
    startGameButton = gcnew Button();
    startGameButton->Text = L"Начать игру";
    startGameButton->Size = Drawing::Size(150, 40);
    startGameButton->Location = Point(125, 220);
    startGameButton->Font = gcnew Drawing::Font("Arial", 12, FontStyle::Bold);
    startGameButton->BackColor = Color::LightGreen;
    startGameButton->Click += gcnew EventHandler(this, &GameSettingsForm::StartGameButton_Click);
    this->Controls->Add(startGameButton);

    // Кнопка Назад
    backButton = gcnew Button();
    backButton->Text = L"Назад";
    backButton->Size = Drawing::Size(150, 40);
    backButton->Location = Point(125, 280);
    backButton->Font = gcnew Drawing::Font("Arial", 12, FontStyle::Bold);
    backButton->BackColor = Color::LightGray;
    backButton->Click += gcnew EventHandler(this, &GameSettingsForm::BackButton_Click);
    this->Controls->Add(backButton);
}

void GameSettingsForm::QuickGameCheckBox_CheckedChanged(System::Object^ sender, System::EventArgs^ e)
{
    // Если выбрана быстрая игра, блокируем выбор количества раундов
    roundsNumeric->Enabled = !quickGameCheckBox->Checked;

    if (quickGameCheckBox->Checked)
    {
        roundsNumeric->Value = 1;
    }
}

void GameSettingsForm::StartGameButton_Click(System::Object^ sender, System::EventArgs^ e)
{
    // Получаем настройки
    int rounds = (int)roundsNumeric->Value;
    int botsCount = (int)botsNumeric->Value;
    bool isQuickGame = quickGameCheckBox->Checked;

    // Здесь можно передать настройки в игровую форму
    // Пока просто открываем игровую форму
    GameForm^ gameForm = gcnew GameForm();
    gameForm->Show();
    this->Hide();
}

void GameSettingsForm::BackButton_Click(System::Object^ sender, System::EventArgs^ e)
{
    this->Close();
}