#pragma once

namespace PythonProject {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    public ref class MainMenuForm : public Form
    {
    public:
        MainMenuForm();

    private:
        Button^ startButton;
        Button^ exitButton;

        void InitializeComponent();
        void StartButton_Click(System::Object^ sender, System::EventArgs^ e);
        void ExitButton_Click(System::Object^ sender, System::EventArgs^ e);
    };
}