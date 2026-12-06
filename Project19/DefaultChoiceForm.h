
#pragma once

#include "Campaign.h"
#include "LevelForm.h"
#include "resourcesControl.h"

namespace Project19 {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;

    public ref class DefaultChoiceForm : public Form
    {
    private:
        Form^ previousWindow;

        array<Button^>^ levelButtons;

        Button^ startButton;
        Button^ backButton;
        Label^ titleLabel;

        int selectedLevelIndex;

    public:
        DefaultChoiceForm(Form^ prev_form);

    protected:
        ~DefaultChoiceForm();

    private:
        void InitializeComponent();

        void LevelButton_Click(Object^ sender, EventArgs^ e);
        void StartButton_Click(Object^ sender, EventArgs^ e);
        void BackButton_Click(Object^ sender, EventArgs^ e);
    };
}
