
#include "LevelForm.h"

namespace Project19
{
    LevelForm::LevelForm(Form^ prev_window, GameSettings^ settings)
    {
        previousWindow = prev_window;
        isCustomLevel = dynamic_cast<CustomChoiceForm^>(previousWindow) != nullptr;

        if (settings == nullptr)
        {
            settings = gcnew GameSettings();
        }

        gameState = gcnew GameState(settings);

        cellSize = 20;
        resultShown = false;

        InitializeComponent();

        RefreshBoard();
        RefreshInformation();

        gameTimer->Start();
    }

    LevelForm::~LevelForm()
    {
        if (gameTimer != nullptr)
        {
            gameTimer->Stop();
            delete gameTimer;
            gameTimer = nullptr;
        }

        if (previousWindow != nullptr)
        {
            previousWindow->Show();
        }
    }

    // ---------------------------------------------------------
    // Создание элементов формы
    // ---------------------------------------------------------

    void LevelForm::InitializeComponent()
    {
        this->Text = L"Обратный тетрис";

        this->StartPosition = FormStartPosition::CenterScreen;

        this->MaximizeBox = false;

        int boardWidth = gameState->Settings->BoardWidth * cellSize;

        int boardHeight = gameState->Settings->VisualBoardHeight * cellSize;

        this->ClientSize = Drawing::Size(boardWidth + 370, boardHeight + 100);

        this->MinimumSize = System::Drawing::Size(boardWidth + 370, boardHeight + 100);
        this->MaximumSize = System::Drawing::Size(boardWidth + 370, boardHeight + 150);

        this->BackColor = Color::FromArgb(35, 35, 40);

        CreateBoard();
        CreateControls();

        gameTimer = gcnew Timer();

        // 20 обновлений в секунду
        gameTimer->Interval = 50;

        gameTimer->Tick += gcnew EventHandler(this, &LevelForm::timer_Tick);
    }

    // ---------------------------------------------------------
    // Вспомогательные методы создания элементов
    // ---------------------------------------------------------

    Button^ LevelForm::CreateButton(String^ text, int x, int y, int width, int height, EventHandler^ handler)
    {
        Button^ button = gcnew Button();

        button->Text = text;

        button->Location = Point(x, y);
        button->Size = Drawing::Size(width, height);

        button->Font = gcnew Drawing::Font(L"Segoe UI", 10, FontStyle::Regular);

        button->FlatStyle = FlatStyle::Flat;

        button->BackColor = Color::FromArgb(65, 65, 75);
        button->ForeColor = Color::White;

        button->Click += handler;

        this->Controls->Add(button);

        return button;
    }

    Label^ LevelForm::CreateLabel(String^ text, int x, int y, int width, int height)
    {
        Label^ label = gcnew Label();

        label->Text = text;

        label->Location = Point(x, y);
        label->Size = Drawing::Size(width, height);

        label->Font = gcnew Drawing::Font(L"Segoe UI", 10, FontStyle::Regular);

        label->ForeColor = Color::White;

        this->Controls->Add(label);

        return label;
    }

    // ---------------------------------------------------------
    // Создание игрового поля
    // ---------------------------------------------------------

    void LevelForm::CreateBoard()
    {
        int width = gameState->Settings->BoardWidth;

        int height = gameState->Settings->VisualBoardHeight;

        boardPanel = gcnew Panel();

        boardPanel->Location = Point(25, 25);

        boardPanel->Size = Drawing::Size(width * cellSize, height * cellSize);

        boardPanel->BackColor = Color::Black;

        boardPanel->BorderStyle = BorderStyle::FixedSingle;

        this->Controls->Add(boardPanel);

        CellPanels = gcnew array<array<Panel^>^>(width);

        for (int x = 0; x < width; x++)
        {
            CellPanels[x] = gcnew array<Panel^>(height);

            for (int y = 0; y < height; y++)
            {
                Panel^ cell = gcnew Panel();

                cell->Location = Point(x * cellSize, y * cellSize);

                cell->Size = Drawing::Size(cellSize, cellSize);

                cell->BorderStyle = BorderStyle::FixedSingle;

                if (y < gameState->Settings->SpawnRows)
                {
                    cell->BackColor = Color::FromArgb(42, 42, 48);
                }
                else
                {
                    cell->BackColor = Color::FromArgb(65, 65, 72);
                }

                CellPanels[x][y] = cell;

                boardPanel->Controls->Add(cell);
            }
        }
    }

    // ---------------------------------------------------------
    // Создание боковой панели управления
    // ---------------------------------------------------------

    void LevelForm::CreateControls()
    {
        int x = boardPanel->Right + 25;
        int y = 30;

        CreateLabel(L"ВЫБОР ФИГУРЫ", x, y, 300, 30);

        y += 40;

        array<String^>^ pieceNames = gcnew array<String^>
        {
            L"I",
            L"O",
            L"T",
            L"L",
            L"J",
            L"S",
            L"Z"
        };

        for (int i = 0; i < pieceNames->Length; i++)
        {
            Button^ button = CreateButton(pieceNames[i], x + i * 42, y, 35, 45, gcnew EventHandler(this, &LevelForm::PieceButton_Click));
            button->Tag = i;
        }

        y += 60;
        CreateLabel(L"УПРАВЛЕНИЕ", x, y, 300, 30);

        y += 40;
        leftButton = CreateButton(L"<", x, y, 65, 40, gcnew EventHandler(this, &LevelForm::leftButton_Click));
        rightButton = CreateButton(L">", x + 75, y, 65, 40, gcnew EventHandler(this, &LevelForm::rightButton_Click));

        y += 50;
        rotateButton = CreateButton(L"Повернуть ↻", x, y, 145, 40, gcnew EventHandler(this, &LevelForm::rotateButton_Click));

        y += 50;
        sendButton = CreateButton(L"Отправить фигуру", x, y, 145, 40, gcnew EventHandler(this, &LevelForm::sendButton_Click));

        y += 50;
        statusLabel = CreateLabel(L"Выберите фигуру", x, y, 300, 40);

        y += 50;
        timeLabel = CreateLabel(L"Время: 00:00", x, y, 250, 30);

        y += 35;
        piecesLabel = CreateLabel(L"Отправлено фигур: 0", x, y, 250, 30);

        y += 35;
        activeLabel = CreateLabel(L"Активных фигур: 0", x, y, 250, 30);

        y += 50;
        CreateButton(L"В меню", x, y, 145, 40, gcnew EventHandler(this, &LevelForm::backButton_Click));
    }

    // ---------------------------------------------------------
    // Выбор фигуры
    // ---------------------------------------------------------

    void LevelForm::PieceButton_Click(Object^ sender, EventArgs^ e)
    {
        Button^ button = safe_cast<Button^>(sender);

        int typeNumber = Convert::ToInt32(button->Tag);

        PieceType type = static_cast<PieceType>(typeNumber);

        if (!GameLogic::SelectPiece(gameState, type))
        {
            statusLabel->Text = L"Не удалось выбрать фигуру.";

            return;
        }

        RefreshBoard();
        RefreshInformation();
    }

    // ---------------------------------------------------------
    // Перемещение выбранной фигуры
    // ---------------------------------------------------------

    void LevelForm::leftButton_Click(Object^ sender, EventArgs^ e)
    {
        GameLogic::MoveSelected(gameState, -1);

        RefreshBoard();
        RefreshInformation();
    }

    void LevelForm::rightButton_Click(Object^ sender, EventArgs^ e)
    {
        GameLogic::MoveSelected(gameState, 1);

        RefreshBoard();
        RefreshInformation();
    }

    void LevelForm::rotateButton_Click(Object^ sender, EventArgs^ e)
    {
        if (!GameLogic::RotateSelected(gameState))
        {
            statusLabel->Text = L"Невозможно повернуть фигуру в этом положении.";
        }

        RefreshBoard();
        RefreshInformation();
    }

    // ---------------------------------------------------------
    // Отправка фигуры
    // ---------------------------------------------------------

    void LevelForm::sendButton_Click(Object^ sender, EventArgs^ e)
    {
        if (!GameLogic::CanSendSelected(gameState))
        {
            statusLabel->Text = L"Сейчас отправить фигуру нельзя.";

            RefreshBoard();

            return;
        }

        GameLogic::SendSelected(gameState);

        statusLabel->Text = L"Фигура отправлена на поле.";

        RefreshBoard();
        RefreshInformation();
    }

    // ---------------------------------------------------------
    // Обновление визуального поля
    // ---------------------------------------------------------

    void LevelForm::RefreshBoard()
    {
        int width = gameState->Settings->BoardWidth;

        int height = gameState->Settings->VisualBoardHeight;

        for (int x = 0; x < width; x++)
        {
            for (int y = 0; y < height; y++)
            {
                GamePiece^ owner = gameState->Cells[x][y]->Owner;

                if (owner == nullptr)
                {
                    if (y < gameState->Settings->SpawnRows)
                    {
                        CellPanels[x][y]->BackColor = Color::FromArgb(42, 42, 48);
                    }
                    else
                    {
                        CellPanels[x][y]->BackColor = Color::FromArgb(65, 65, 72);
                    }

                    continue;
                }

                switch (owner->Status)
                {
                case PieceStatus::Active:
                    CellPanels[x][y]->BackColor = Color::MediumPurple;
                    break;

                case PieceStatus::Fixed:
                    CellPanels[x][y]->BackColor = Color::Gold;
                    break;

                default:
                    CellPanels[x][y]->BackColor = Color::LimeGreen;
                    break;
                }
            }
        }

        GamePiece^ selected = gameState->SelectedPiece;

        if (selected != nullptr)
        {
            bool canSend = GameLogic::CanSendSelected(gameState);

            Color selectedColor = canSend ? Color::LimeGreen : Color::Red;

            array<CellPosition>^ shape = GameLogic::GetShape(selected);

            for each (CellPosition cell in shape)
            {
                int x = selected->X + cell.X;
                int y = selected->Y + cell.Y;

                if (x < 0 || x >= width || y < 0 || y >= height)
                {
                    continue;
                }

                CellPanels[x][y]->BackColor = selectedColor;
            }
        }

        for each (int row in gameState->RowsToAnimate)
        {
            for (int x = 0; x < width; x++)
            {
                CellPanels[x][row]->BackColor = Color::White;
            }
        }
    }

    // ---------------------------------------------------------
    // Обновление информации
    // ---------------------------------------------------------

    void LevelForm::RefreshInformation()
    {
        int seconds = (int)(gameState->ElapsedTimeMilliseconds / 1000);

        int minutes = seconds / 60;
        seconds %= 60;

        timeLabel->Text = String::Format(L"Время: {0:D2}:{1:D2}", minutes, seconds);

        piecesLabel->Text = String::Format(L"Отправлено фигур: {0}", gameState->SentPiecesCount);

        activeLabel->Text = String::Format(L"Активных фигур: {0}", gameState->ActivePieces->Count);

        rotateButton->Enabled = gameState->SelectedPiece != nullptr;

        sendButton->Enabled = gameState->SelectedPiece != nullptr;
    }

    // ---------------------------------------------------------
    // Игровой таймер
    // ---------------------------------------------------------

    void LevelForm::timer_Tick(Object^ sender, EventArgs^ e)
    {
        GameLogic::Update(gameState, gameTimer->Interval);

        RefreshBoard();
        RefreshInformation();

        if (gameState->Result == GameResult::Running) return;

        gameTimer->Stop();

        if (resultShown) return;
        resultShown = true;


        array<int>^ statistics = ReadUserFile();

        if (isCustomLevel)
        {
            if (gameState->Result == GameResult::Won)
            {
                statistics[2]++;
            }
            else
            {
                statistics[3]++;
            }
        }
        else
        {
            if (gameState->Result == GameResult::Won)
            {
                statistics[0]++;
            }
            else
            {
                statistics[1]++;
            }
        }

        WriteUserFile(statistics[0], statistics[1], statistics[2], statistics[3]);


        if (gameState->Result == GameResult::Won)
        {
            statusLabel->Text = L"ПОБЕДА! Фигура закрепилась за пределами поля.";

            MessageBox::Show(L"Поздравляем! Вы победили!", L"Игра завершена", MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
        else
        {
            statusLabel->Text = L"ПОРАЖЕНИЕ! Игра завершена.";

            MessageBox::Show(L"Игра окончена. Вы проиграли.", L"Игра завершена", MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    // ---------------------------------------------------------
    // Возврат в предыдущее окно
    // ---------------------------------------------------------

    void LevelForm::backButton_Click(Object^ sender, EventArgs^ e)
    {
        gameTimer->Stop();

        if (previousWindow != nullptr)
        {
            previousWindow->Show();
        }

        this->Close();
    }
}
