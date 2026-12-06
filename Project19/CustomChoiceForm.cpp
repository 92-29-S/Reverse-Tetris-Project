
#include "CustomChoiceForm.h"

namespace Project19 {

    CustomChoiceForm::CustomChoiceForm(Form^ prev_form)
    {
        previousWindow = prev_form;
        InitializeComponent();
    }

    CustomChoiceForm::~CustomChoiceForm()
    {
        if (previousWindow != nullptr)
        {
            previousWindow->Show();
        }
    }

    Label^ CustomChoiceForm::CreateLabel(String^ text, int x, int y, int width)
    {
        Label^ label = gcnew Label();

        label->Text = text;
        label->Location = Point(x, y);
        label->Size = Drawing::Size(width, 25);
        label->BackColor = Color::Transparent;
        label->TextAlign = ContentAlignment::MiddleLeft;

        this->Controls->Add(label);

        return label;
    }

    NumericUpDown^ CustomChoiceForm::CreateNumeric(int x, int y, int minValue, int maxValue, int defaultValue)
    {
        NumericUpDown^ numeric = gcnew NumericUpDown();

        numeric->Location = Point(x, y);
        numeric->Size = Drawing::Size(100, 25);
        numeric->Minimum = minValue;
        numeric->Maximum = maxValue;
        numeric->Value = defaultValue;

        this->Controls->Add(numeric);

        return numeric;
    }

    void CustomChoiceForm::InitializeComponent()
    {
        this->Text = L"Обратный тетрис - Свой уровень";
        this->ClientSize = Drawing::Size(500, 620);
        this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
        this->MaximizeBox = false;
        this->StartPosition = FormStartPosition::CenterScreen;

        this->BackgroundImage = cli::safe_cast<Drawing::Image^>(Image::FromFile(GetResourcesDirectory(RES_BACKGROUND_PATH)));

        this->BackgroundImageLayout = ImageLayout::Stretch;

        Label^ title = CreateLabel(L"Настройки пользовательского уровня", 75, 10, 350);

        title->TextAlign = ContentAlignment::MiddleCenter;
        title->Font = gcnew Drawing::Font(L"Arial", 12, FontStyle::Bold);

        CreateLabel(L"Ширина поля:", 40, 55, 220);
        boardWidthInput = CreateNumeric(300, 55, 6, 20, 10);

        CreateLabel(L"Высота поля:", 40, 90, 220);
        boardHeightInput = CreateNumeric(300, 90, 10, 30, 20);

        CreateLabel(L"Строки появления фигур:", 40, 125, 220);
        spawnRowsInput = CreateNumeric(300, 125, 1, 10, 4);

        CreateLabel(L"Максимум активных фигур:", 40, 160, 220);
        maxActiveInput = CreateNumeric(300, 160, 1, 10, 3);

        CreateLabel(L"Интервал падения (мс):", 40, 195, 220);
        fallIntervalInput = CreateNumeric(300, 195, 100, 3000, 500);

        timeLimitCheck = gcnew CheckBox();
        timeLimitCheck->Text = L"Ограничить время игры";
        timeLimitCheck->Location = Point(40, 240);
        timeLimitCheck->Size = Drawing::Size(230, 25);
        timeLimitCheck->BackColor = Color::Transparent;
        this->Controls->Add(timeLimitCheck);

        CreateLabel(L"Время (секунды):", 40, 270, 220);
        timeLimitInput = CreateNumeric(300, 270, 10, 3600, 120);
        timeLimitInput->Enabled = false;

        pieceLimitCheck = gcnew CheckBox();
        pieceLimitCheck->Text = L"Ограничить количество фигур";
        pieceLimitCheck->Location = Point(40, 310);
        pieceLimitCheck->Size = Drawing::Size(250, 25);
        pieceLimitCheck->BackColor = Color::Transparent;
        this->Controls->Add(pieceLimitCheck);

        CreateLabel(L"Количество фигур:", 40, 340, 220);
        pieceLimitInput = CreateNumeric(300, 340, 1, 500, 30);
        pieceLimitInput->Enabled = false;

        clearRowsCheck = gcnew CheckBox();
        clearRowsCheck->Text = L"Очищать заполненные ряды";
        clearRowsCheck->Location = Point(40, 380);
        clearRowsCheck->Size = Drawing::Size(300, 25);
        clearRowsCheck->Checked = true;
        clearRowsCheck->BackColor = Color::Transparent;
        this->Controls->Add(clearRowsCheck);

        CreateLabel(L"Сложность ИИ:", 40, 425, 220);

        difficultyCombo = gcnew ComboBox();
        difficultyCombo->Location = Point(300, 425);
        difficultyCombo->Size = Drawing::Size(140, 25);
        difficultyCombo->DropDownStyle = ComboBoxStyle::DropDownList;

        difficultyCombo->Items->Add(L"Лёгкая");
        difficultyCombo->Items->Add(L"Средняя");
        difficultyCombo->Items->Add(L"Сложная");
        difficultyCombo->SelectedIndex = 1;

        this->Controls->Add(difficultyCombo);

        timeLimitCheck->CheckedChanged += gcnew EventHandler(this, &CustomChoiceForm::StartButton_Click);

        pieceLimitCheck->CheckedChanged += gcnew EventHandler(this, &CustomChoiceForm::StartButton_Click);

        startButton = gcnew Button();
        startButton->Text = L"Начать игру";
        startButton->Location = Point(75, 510);
        startButton->Size = Drawing::Size(150, 50);
        startButton->Click += gcnew EventHandler(this, &CustomChoiceForm::StartButton_Click);

        backButton = gcnew Button();
        backButton->Text = L"Назад";
        backButton->Location = Point(275, 510);
        backButton->Size = Drawing::Size(150, 50);
        backButton->Click += gcnew EventHandler(this, &CustomChoiceForm::BackButton_Click);

        this->Controls->Add(startButton);
        this->Controls->Add(backButton);
    }

    void CustomChoiceForm::StartButton_Click(Object^ sender, EventArgs^ e)
    {
        if (sender == timeLimitCheck)
        {
            timeLimitInput->Enabled = timeLimitCheck->Checked;
            return;
        }

        if (sender == pieceLimitCheck)
        {
            pieceLimitInput->Enabled = pieceLimitCheck->Checked;
            return;
        }

        GameSettings^ settings = gcnew GameSettings();

        settings->BoardWidth = Decimal::ToInt32(boardWidthInput->Value);
        settings->BoardHeight = Decimal::ToInt32(boardHeightInput->Value);
        settings->SpawnRows = Decimal::ToInt32(spawnRowsInput->Value);

        settings->MaxActivePieces = Decimal::ToInt32(maxActiveInput->Value);

        settings->FallIntervalMilliseconds = Decimal::ToInt32(fallIntervalInput->Value);

        settings->UseTimeLimit = timeLimitCheck->Checked;
        settings->TimeLimitSeconds = Decimal::ToInt32(timeLimitInput->Value);

        settings->UsePieceLimit = pieceLimitCheck->Checked;
        settings->PieceLimit = Decimal::ToInt32(pieceLimitInput->Value);

        settings->ClearCompletedRows = clearRowsCheck->Checked;

        switch (difficultyCombo->SelectedIndex)
        {
        case 0:
            settings->Difficulty = AIDifficulty::Easy;
            break;

        case 1:
            settings->Difficulty = AIDifficulty::Medium;
            break;

        case 2:
            settings->Difficulty = AIDifficulty::Hard;
            break;

        default:
            settings->Difficulty = AIDifficulty::Medium;
            break;
        }

        LevelForm^ game = gcnew LevelForm(this, settings);

        this->Hide();
        game->Show();
    }

    void CustomChoiceForm::BackButton_Click(Object^ sender, EventArgs^ e)
    {
        previousWindow->Show();
        this->Close();
    }
}
