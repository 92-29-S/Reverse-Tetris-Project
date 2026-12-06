#pragma once

#include "DefaultChoiceForm.h"
#include "CustomChoiceForm.h"
#include "resourcesControl.h"

namespace Project19 {
    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    public ref class StartForm : public System::Windows::Forms::Form
    {
    public:
        StartForm();

    protected:
        ~StartForm();

    private: System::Windows::Forms::Button^ button1;
    private: System::Windows::Forms::Button^ button2;
    private: System::Windows::Forms::Button^ button3;
    private: System::Windows::Forms::Label^ label1;
    private: System::Windows::Forms::Label^ label2;
    private: System::Windows::Forms::Label^ label3;
    private: System::Windows::Forms::Timer^ timer1;
    private: System::ComponentModel::IContainer^ components;


    private:
        void InitializeComponent(void);
#pragma endregion
    private: System::Void MyForm_VisibleChanged(System::Object^ sender, System::EventArgs^ e);

    private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e);
    private: System::Void button2_Click(System::Object^ sender, System::EventArgs^ e);
    private: System::Void button3_Click(System::Object^ sender, System::EventArgs^ e);

    private: void RefreshStatistics();
    };
}