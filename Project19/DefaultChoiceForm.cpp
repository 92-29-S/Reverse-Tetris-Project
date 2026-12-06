
#include "DefaultChoiceForm.h"

namespace Project19 {

    DefaultChoiceForm::DefaultChoiceForm(Form^ prev_form)
    {
        previousWindow = prev_form;
        selectedLevelIndex = -1;

        InitializeComponent();
    }

    DefaultChoiceForm::~DefaultChoiceForm()
    {
        if (previousWindow != nullptr)
        {
            previousWindow->Show();
        }
    }

    void DefaultChoiceForm::InitializeComponent()
    {
        this->Text = L"Обратный тетрис - Кампания";
        this->ClientSize = Drawing::Size(500, 500);
        this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
        this->MaximizeBox = false;
        this->StartPosition = FormStartPosition::CenterScreen;

        this->BackgroundImage = cli::safe_cast<Drawing::Image^>(Image::FromFile(GetResourcesDirectory(RES_BACKGROUND_PATH)));
        this->BackgroundImageLayout = ImageLayout::Stretch;

        titleLabel = gcnew Label();
        titleLabel->Text = L"Выберите уровень";
        titleLabel->Location = Point(100, 5);
        titleLabel->Size = Drawing::Size(300, 30);
        titleLabel->TextAlign = ContentAlignment::MiddleCenter;
        titleLabel->BackColor = Color::Transparent;
        titleLabel->Font = gcnew Drawing::Font(L"Arial", 14, FontStyle::Bold);

        this->Controls->Add(titleLabel);

        levelButtons = gcnew array<Button^>(Campaign::LevelCount);

        for (int i = 0; i < Campaign::LevelCount; i++)
        {
            Button^ currentButton = gcnew Button();

            currentButton->Text = Campaign::GetLevelName(i);
            currentButton->Tag = i;

            currentButton->Size = Drawing::Size(180, 55);

            int column = i % 2, row = i / 2;

            currentButton->Location = Point(55 + column * 210, 45 + row * 75);

            currentButton->Font = gcnew Drawing::Font(L"Arial", 9, FontStyle::Regular);

            currentButton->BackColor = SystemColors::Control;
            currentButton->UseVisualStyleBackColor = false;

            currentButton->Click += gcnew EventHandler(this, &DefaultChoiceForm::LevelButton_Click);

            levelButtons[i] = currentButton;
            this->Controls->Add(currentButton);
        }

        startButton = gcnew Button();
        startButton->Text = L"Начать игру";
        startButton->Location = Point(75, 365);
        startButton->Size = Drawing::Size(150, 50);
        startButton->Enabled = false;
        startButton->Click += gcnew EventHandler(this, &DefaultChoiceForm::StartButton_Click);

        backButton = gcnew Button();
        backButton->Text = L"Назад";
        backButton->Location = Point(275, 365);
        backButton->Size = Drawing::Size(150, 50);
        backButton->Click += gcnew EventHandler(this, &DefaultChoiceForm::BackButton_Click);

        this->Controls->Add(startButton);
        this->Controls->Add(backButton);
    }

    void DefaultChoiceForm::LevelButton_Click(Object^ sender, EventArgs^ e)
    {
        Button^ clickedButton = safe_cast<Button^>(sender);

        selectedLevelIndex = safe_cast<int>(clickedButton->Tag);

        for each (Button ^ currentButton in levelButtons)
        {
            currentButton->BackColor = SystemColors::Control;
        }

        clickedButton->BackColor = Color::LightGreen;

        startButton->Enabled = true;
    }

    void DefaultChoiceForm::StartButton_Click(Object^ sender, EventArgs^ e)
    {
        if (selectedLevelIndex < 0 || selectedLevelIndex >= Campaign::LevelCount)
        {
            return;
        }

        GameSettings^ settings = Campaign::CreateSettings(selectedLevelIndex);

        LevelForm^ game = gcnew LevelForm(this, settings);

        this->Hide();
        game->Show();
    }

    void DefaultChoiceForm::BackButton_Click(Object^ sender, EventArgs^ e)
    {
        previousWindow->Show();
        this->Close();
    }
}
