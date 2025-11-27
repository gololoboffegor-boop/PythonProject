#pragma once

namespace PythonProject {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class MyForm : public System::Windows::Forms::Form
	{
	public:
		MyForm(void)
		{
			InitializeComponent();
		}

	protected:
		~MyForm()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		System::ComponentModel::Container^ components;

		// Обработчики событий - ТОЛЬКО ОБЪЯВЛЕНИЯ
		void ButtonStart_Click(System::Object^ sender, System::EventArgs^ e);
		void ButtonSettings_Click(System::Object^ sender, System::EventArgs^ e);
		void ButtonAbout_Click(System::Object^ sender, System::EventArgs^ e);
		void ButtonExit_Click(System::Object^ sender, System::EventArgs^ e);

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->components = gcnew System::ComponentModel::Container();
			this->Size = System::Drawing::Size(400, 500);
			this->Text = L"Змейка - Главное меню";
			this->Padding = System::Windows::Forms::Padding(0);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->StartPosition = FormStartPosition::CenterScreen;
			this->BackColor = Color::LightBlue;

			// Создаем кнопки
			Button^ buttonStart = gcnew Button();
			buttonStart->Location = Point(100, 150);
			buttonStart->Size = Drawing::Size(200, 40);
			buttonStart->Text = L"Начать игру";
			buttonStart->Click += gcnew EventHandler(this, &MyForm::ButtonStart_Click);
			this->Controls->Add(buttonStart);

			Button^ buttonSettings = gcnew Button();
			buttonSettings->Location = Point(100, 210);
			buttonSettings->Size = Drawing::Size(200, 40);
			buttonSettings->Text = L"Настройки";
			buttonSettings->Click += gcnew EventHandler(this, &MyForm::ButtonSettings_Click);
			this->Controls->Add(buttonSettings);

			Button^ buttonAbout = gcnew Button();
			buttonAbout->Location = Point(100, 270);
			buttonAbout->Size = Drawing::Size(200, 40);
			buttonAbout->Text = L"О создателях";
			buttonAbout->Click += gcnew EventHandler(this, &MyForm::ButtonAbout_Click);
			this->Controls->Add(buttonAbout);

			Button^ buttonExit = gcnew Button();
			buttonExit->Location = Point(100, 330);
			buttonExit->Size = Drawing::Size(200, 40);
			buttonExit->Text = L"Выход";
			buttonExit->Click += gcnew EventHandler(this, &MyForm::ButtonExit_Click);
			this->Controls->Add(buttonExit);
		}
#pragma endregion
	};
}