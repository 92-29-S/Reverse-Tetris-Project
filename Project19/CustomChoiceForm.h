
#pragma once

#include "GameLogic.h"
#include "LevelForm.h"
#include "resourcesControl.h"

namespace Project19 {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;

    public ref class CustomChoiceForm : public Form
    {
    private:
        Form^ previousWindow;

        NumericUpDown^ boardWidthInput;
        NumericUpDown^ boardHeightInput;
        NumericUpDown^ spawnRowsInput;
        NumericUpDown^ maxActiveInput;
        NumericUpDown^ fallIntervalInput;

        NumericUpDown^ timeLimitInput;
        NumericUpDown^ pieceLimitInput;

        CheckBox^ timeLimitCheck;
        CheckBox^ pieceLimitCheck;
        CheckBox^ clearRowsCheck;

        ComboBox^ difficultyCombo;

        Button^ startButton;
        Button^ backButton;

        Label^ CreateLabel(String^ text, int x, int y, int width);

        NumericUpDown^ CreateNumeric(int x, int y, int minValue, int maxValue, int defaultValue);

        void InitializeComponent();

        void StartButton_Click(Object^ sender, EventArgs^ e);
        void BackButton_Click(Object^ sender, EventArgs^ e);

    public:
        CustomChoiceForm(Form^ prev_form);

    protected:
        ~CustomChoiceForm();
    };
}
