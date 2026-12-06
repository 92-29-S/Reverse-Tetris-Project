#include "StartForm.h" 


namespace Project19 {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

    /// <summary>
    /// —водка дл€ StartForm
    /// </summary>
    StartForm::StartForm()
        {
            InitializeComponent();
            //
            //TODO: добавьте код конструктора
            //
        }

    StartForm::~StartForm()
        {
            if (components)
            {
                delete components;
            }
        }


#pragma region Windows Form Designer generated code
        /// <summary>
        /// “ребуемый метод дл€ поддержки конструктора Ч не измен€йте 
        /// содержимое этого метода с помощью редактора кода.
        /// </summary>
        void StartForm::InitializeComponent(void)
        {
            this->components = (gcnew System::ComponentModel::Container());
            this->button1 = (gcnew System::Windows::Forms::Button());
            this->button2 = (gcnew System::Windows::Forms::Button());
            this->button3 = (gcnew System::Windows::Forms::Button());
            this->label1 = (gcnew System::Windows::Forms::Label());
            this->label2 = (gcnew System::Windows::Forms::Label());
            this->label3 = (gcnew System::Windows::Forms::Label());
            this->timer1 = (gcnew System::Windows::Forms::Timer(this->components));
            this->SuspendLayout();
            // 
            // button1
            // 
            this->button1->Location = System::Drawing::Point(50, 440);
            this->button1->Name = L"button1";
            this->button1->Size = System::Drawing::Size(200, 50);
            this->button1->TabIndex = 1;
            this->button1->Text = L"—оздать свой собственный уровень";
            this->button1->Click += gcnew System::EventHandler(this, &StartForm::button1_Click);
            this->button1->Enabled = true;
            // 
            // button2
            // 
            this->button2->Location = System::Drawing::Point(250, 440);
            this->button2->Name = L"button2";
            this->button2->Size = System::Drawing::Size(200, 50);
            this->button2->TabIndex = 2;
            this->button2->Text = L"¬ыбрать существующий уровень";
            this->button2->Click += gcnew System::EventHandler(this, &StartForm::button2_Click);
            this->button2->Enabled = true;
            // 
            // button3
            // 
            this->button3->Location = System::Drawing::Point(375, 0);
            this->button3->Name = L"button3";
            this->button3->Size = System::Drawing::Size(125, 50);
            this->button3->TabIndex = 3;
            this->button3->Text = L"ќбновить статистику";
            this->button3->Click += gcnew System::EventHandler(this, &StartForm::button3_Click);
            this->button3->Enabled = true;
            // 
            // label1
            // 
            this->label1->BackColor = System::Drawing::Color::Transparent;
            this->label1->Location = System::Drawing::Point(65, 70);
            this->label1->Name = L"label1";
            this->label1->Size = System::Drawing::Size(400, 30);
            this->label1->TabIndex = 0;
            this->label1->Text = L" оличество побед: -";
            this->label1->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
            // 
            // label2
            // 
            this->label2->BackColor = System::Drawing::Color::Transparent;
            this->label2->Location = System::Drawing::Point(65, 100);
            this->label2->Name = L"label2";
            this->label2->Size = System::Drawing::Size(400, 30);
            this->label2->TabIndex = 0;
            this->label2->Text = L" оличество поражений: -";
            this->label2->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
            // 
            // label3
            // 
            this->label3->BackColor = System::Drawing::Color::Transparent;
            this->label3->Location = System::Drawing::Point(65, 130);
            this->label3->Name = L"label3";
            this->label3->Size = System::Drawing::Size(400, 30);
            this->label3->TabIndex = 0;
            this->label3->Text = L"";
            this->label3->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
            // 
            // StartForm
            // 
            this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->BackColor = System::Drawing::SystemColors::Control;
            this->BackgroundImage = (cli::safe_cast<System::Drawing::Image^>(Image::FromFile(GetResourcesDirectory(RES_BACKGROUND_PATH))));
            this->BackgroundImageLayout = System::Windows::Forms::ImageLayout::Stretch;
            this->ClientSize = System::Drawing::Size(500, 500);
            this->Controls->Add(this->button1);
            this->Controls->Add(this->button2);
            this->Controls->Add(this->button3);
            this->Controls->Add(this->label1);
            this->Controls->Add(this->label2);
            this->Controls->Add(this->label3);
            this->DoubleBuffered = true;
            this->VisibleChanged += gcnew System::EventHandler(this, &StartForm::MyForm_VisibleChanged);
            this->Name = L"StartForm";
            this->Text = L"ќбратный тетрис - √лавное меню";
            this->ResumeLayout(false);
        }
#pragma endregion
        System::Void StartForm::MyForm_VisibleChanged(System::Object^ sender, System::EventArgs^ e)
        {
            if (this->Visible)
            {
                RefreshStatistics();
            }
        }

    System::Void StartForm::button1_Click(System::Object^ sender, System::EventArgs^ e)
    {
        CustomChoiceForm^ form = gcnew CustomChoiceForm(this);
        this->Hide();
        form->Show();
    }

    System::Void StartForm::button2_Click(System::Object^ sender, System::EventArgs^ e)
    {
        DefaultChoiceForm^ form = gcnew DefaultChoiceForm(this);
        this->Hide();
        form->Show();
    }
    System::Void StartForm::button3_Click(System::Object^ sender, System::EventArgs^ e) {
        this->RefreshStatistics();
    }

    void StartForm::RefreshStatistics()
    {
        array<int>^ statistics = ReadUserFile();

        this->label1->Text = L" ампани€: победы Ч " + statistics[0].ToString() + L", поражени€ Ч " + statistics[1].ToString();
        this->label2->Text = L"—вои уровни: победы Ч " + statistics[2].ToString() + L", поражени€ Ч " + statistics[3].ToString();
    }
}