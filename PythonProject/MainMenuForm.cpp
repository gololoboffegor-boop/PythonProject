#include "MainMenuForm.h"
#include "GameSettingsForm.h"

using namespace PythonProject;

MainMenuForm::MainMenuForm()
{
    InitializeComponent();
}

void MainMenuForm::InitializeComponent()
{
    this->Size = Drawing::Size(400, 300);
    this->Text = L"Змейка - Главное меню";
    this->StartPosition = FormStartPosition::CenterScreen;
    this->BackColor = Color::LightBlue;
    this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;

    // Заголовок
    Label^ titleLabel = gcnew Label();
    titleLabel->Text = L"ЗМЕЙКА";
    titleLabel->Size = Drawing::Size(300, 50);
    titleLabel->Location = Point(50, 30);
    titleLabel->Font = gcnew Drawing::Font("Arial", 24, FontStyle::Bold);
    titleLabel->ForeColor = Color::DarkBlue;
    titleLabel->TextAlign = ContentAlignment::MiddleCenter;
    this->Controls->Add(titleLabel);

    // Кнопка Начать
    startButton = gcnew Button();
    startButton->Text = L"Начать игру";
    startButton->Size = Drawing::Size(200, 40);
    startButton->Location = Point(100, 120);
    startButton->Font = gcnew Drawing::Font("Arial", 12, FontStyle::Bold);
    startButton->BackColor = Color::LightGreen;
    startButton->Click += gcnew EventHandler(this, &MainMenuForm::StartButton_Click);
    this->Controls->Add(startButton);

    // Кнопка Выход
    exitButton = gcnew Button();
    exitButton->Text = L"Выход";
    exitButton->Size = Drawing::Size(200, 40);
    exitButton->Location = Point(100, 180);
    exitButton->Font = gcnew Drawing::Font("Arial", 12, FontStyle::Bold);
    exitButton->BackColor = Color::LightCoral;
    exitButton->Click += gcnew EventHandler(this, &MainMenuForm::ExitButton_Click);
    this->Controls->Add(exitButton);
}

void MainMenuForm::StartButton_Click(System::Object^ sender, System::EventArgs^ e)
{
    // Открываем форму настроек игры
    GameSettingsForm^ settingsForm = gcnew GameSettingsForm();
    settingsForm->ShowDialog();
}

void MainMenuForm::ExitButton_Click(System::Object^ sender, System::EventArgs^ e)
{
    this->Close();
}