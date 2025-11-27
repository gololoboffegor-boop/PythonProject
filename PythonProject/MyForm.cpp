#include "MyForm.h"
#include "GameForm.h"
// #include "MainMenuForm.h" // ? УДАЛИТЕ эту строку

using namespace System;
using namespace System::Windows::Forms;

// РЕАЛИЗАЦИЯ методов
void PythonProject::MyForm::ButtonStart_Click(System::Object^ sender, System::EventArgs^ e)
{
    this->Hide();                    // Скрываем главное меню
    GameForm^ gameForm = gcnew GameForm();  // Создаем игровую форму
    gameForm->ShowDialog();          // Показываем игровую форму
    this->Show();                    // Показываем меню снова после игры
}

void PythonProject::MyForm::ButtonSettings_Click(System::Object^ sender, System::EventArgs^ e)
{
    MessageBox::Show("Настройки будут доступны позже!", "Информация");
}

void PythonProject::MyForm::ButtonAbout_Click(System::Object^ sender, System::EventArgs^ e)
{
    MessageBox::Show("Игра 'Змейка'\nРазработана студентами", "О создателях");
}

void PythonProject::MyForm::ButtonExit_Click(System::Object^ sender, System::EventArgs^ e)
{
    Application::Exit();
}

[STAThreadAttribute]
int main(array<String^>^ args)
{
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    Application::Run(gcnew PythonProject::MyForm()); // ? ИЗМЕНИТЕ на MyForm
    return 0;
}