#pragma once
#include "GameForm.h"

namespace PythonProject {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    public ref class GameSettingsForm : public Form
    {
    public:
        GameSettingsForm();

    private:
        NumericUpDown^ roundsNumeric;
        NumericUpDown^ botsNumeric;
        CheckBox^ quickGameCheckBox;
        Button^ startGameButton;
        Button^ backButton;

        void InitializeComponent();
        void QuickGameCheckBox_CheckedChanged(System::Object^ sender, System::EventArgs^ e);
        void StartGameButton_Click(System::Object^ sender, System::EventArgs^ e);
        void BackButton_Click(System::Object^ sender, System::EventArgs^ e);
    };
}