
#include "GameLogic.h"

namespace Project19
{
    GamePiece::GamePiece()
    {
        Id = 0;
        Type = PieceType::I;

        X = 0;
        Y = 0;

        Rotation = 0;

        Status = PieceStatus::Selected;

        FallAccumulatorMs = 0;

        AIThinkingAccumulatorMs = 0;
        AIMoveAccumulatorMs = 0;

        AITargetX = 0;
        AIHasTarget = false;
    }

    BoardCell::BoardCell()
    {
        Owner = nullptr;
    }

    GameSettings::GameSettings()
    {
        BoardWidth = 10;
        BoardHeight = 20;

        SpawnRows = 4;

        MaxActivePieces = 3;

        UseTimeLimit = false;
        TimeLimitSeconds = 120;

        UsePieceLimit = false;
        PieceLimit = 30;

        ClearCompletedRows = true;

        Difficulty = AIDifficulty::Medium;

        FallIntervalMilliseconds = 500;
    }

    GameState::GameState(GameSettings^ settings)
    {
        Settings = settings;

        Cells = gcnew array<array<BoardCell^>^>(settings->BoardWidth);

        for (int x = 0; x < settings->BoardWidth; x++)
        {
            Cells[x] = gcnew array<BoardCell^>(settings->VisualBoardHeight);

            for (int y = 0; y < settings->VisualBoardHeight; y++)
            {
                Cells[x][y] = gcnew BoardCell();
            }
        }

        ActivePieces = gcnew List<GamePiece^>();

        RowsToAnimate = gcnew List<int>();

        SelectedPiece = nullptr;
        EntryGatePiece = nullptr;

        AIRandom = gcnew Random();

        Result = GameResult::Running;

        SentPiecesCount = 0;
        ElapsedTimeMilliseconds = 0;

        NextPieceId = 1;
    }

    // ---------------------------------------------------------
    // Описание фигур
    // ---------------------------------------------------------


    array<CellPosition>^ GameLogic::GetBaseShape(PieceType type)
    {
        switch (type)
        {
        case PieceType::I:
        {
            return gcnew array<CellPosition>
            {
                CellPosition(0, 0), CellPosition(1, 0), CellPosition(2, 0), CellPosition(3, 0)
            };
        }

        case PieceType::O:
        {
            return gcnew array<CellPosition>
            {
                CellPosition(0, 0), CellPosition(1, 0), CellPosition(0, 1), CellPosition(1, 1)
            };
        }

        case PieceType::T:
        {
            return gcnew array<CellPosition>
            {
                CellPosition(0, 0), CellPosition(1, 0), CellPosition(2, 0), CellPosition(1, 1)
            };
        }

        case PieceType::L:
        {
            return gcnew array<CellPosition>
            {
                CellPosition(0, 0), CellPosition(0, 1), CellPosition(0, 2), CellPosition(1, 2)
            };
        }

        case PieceType::J:
        {
            return gcnew array<CellPosition>
            {
                CellPosition(1, 0), CellPosition(1, 1), CellPosition(0, 2), CellPosition(1, 2)
            };
        }

        case PieceType::S:
        {
            return gcnew array<CellPosition>
            {
                CellPosition(1, 0), CellPosition(2, 0), CellPosition(0, 1), CellPosition(1, 1)
            };
        }

        case PieceType::Z:
        {
            return gcnew array<CellPosition>
            {
                CellPosition(0, 0), CellPosition(1, 0), CellPosition(1, 1), CellPosition(2, 1)
            };
        }
        }

        return nullptr;
    }

    array<CellPosition>^ GameLogic::GetShape(GamePiece^ piece)
    {
        if (piece == nullptr) return nullptr;

        array<CellPosition>^ shape = GetBaseShape(piece->Type);

        if (shape == nullptr || shape->Length == 0) return shape;

        int rotation = ((piece->Rotation % 4) + 4) % 4;

        if (piece->Type == PieceType::O) return shape;

        for (int r = 0; r < rotation; r++)
        {
            int maxY = 0;

            for each (CellPosition cell in shape)
            {
                if (cell.Y > maxY)
                {
                    maxY = cell.Y;
                }
            }

            int height = maxY + 1;

            List<CellPosition>^ rotated = gcnew List<CellPosition>();

            int minX = Int32::MaxValue;
            int minY = Int32::MaxValue;

            // Преобразование:
            // x' = height - 1 - y
            // y' = x
            for each (CellPosition cell in shape)
            {
                int newX = height - 1 - cell.Y;
                int newY = cell.X;

                rotated->Add(CellPosition(newX, newY));

                minX = Math::Min(minX, newX);
                minY = Math::Min(minY, newY);
            }


            // Нормализуем координаты: минимальные X и Y должны быть равны нулю.
            for (int i = 0; i < rotated->Count; i++)
            {
                CellPosition cell = rotated[i];

                cell.X -= minX;
                cell.Y -= minY;

                rotated[i] = cell;
            }

            shape = rotated->ToArray();
        }

        return shape;
    }

    // ---------------------------------------------------------
    // Работа с матрицей
    // ---------------------------------------------------------

    void GameLogic::WritePieceCells(GameState^ state, GamePiece^ piece)
    {
        array<CellPosition>^ shape = GetShape(piece);

        for each (CellPosition cell in shape)
        {
            int x = piece->X + cell.X;
            int y = piece->Y + cell.Y;

            state->Cells[x][y]->Owner = piece;
        }
    }

    array<CellPosition>^ GameLogic::GetPieceCells(GameState^ state, GamePiece^ piece)
    {
        List<CellPosition>^ cells = gcnew List<CellPosition>();

        for (int x = 0; x < state->Settings->BoardWidth; x++)
        {
            for (int y = 0; y < state->Settings->VisualBoardHeight; y++)
            {
                if (state->Cells[x][y]->Owner == piece)
                {
                    cells->Add(CellPosition(x - piece->X, y - piece->Y));
                }
            }
        }

        return cells->ToArray();
    }

    void GameLogic::ClearPieceCells(GameState^ state, GamePiece^ piece)
    {
        array<CellPosition>^ figureCells = GetPieceCells(state, piece);

        for each (CellPosition cell in figureCells)
        {
            int x = piece->X + cell.X;
            int y = piece->Y + cell.Y;

            if (x < 0 || x >= state->Settings->BoardWidth) continue;

            if (y < 0 || y >= state->Settings->VisualBoardHeight) continue;

            if (state->Cells[x][y]->Owner == piece)
            {
                state->Cells[x][y]->Owner = nullptr;
            }
        }
    }

    void GameLogic::MovePiece(GameState^ state, GamePiece^ piece, int newX, int newY)
    {
        int oldX = piece->X, oldY = piece->Y;

        array<CellPosition>^ oldFigureCells = GetPieceCells(state, piece);
        ClearPieceCells(state, piece);
        for each (CellPosition cell in oldFigureCells)
        {
            int x = piece->X + cell.X + newX - oldX;
            int y = piece->Y + cell.Y + newY - oldY;

            state->Cells[x][y]->Owner = piece;
        }

        piece->X = newX;
        piece->Y = newY;
    }

    // ---------------------------------------------------------
    // Выбор и перемещение фигуры
    // ---------------------------------------------------------

    bool GameLogic::CanPlace(GameState^ state, GamePiece^ piece, int newX, int newY)
    {
        array<CellPosition>^ shape = GetShape(piece);

        for each (CellPosition cell in shape)
        {
            int x = newX + cell.X;
            int y = newY + cell.Y;

            if (x < 0 || x >= state->Settings->BoardWidth) return false;

            if (y < 0 || y >= state->Settings->VisualBoardHeight) return false;

            GamePiece^ owner = state->Cells[x][y]->Owner;

            if (owner != nullptr && owner != piece) return false;
        }

        return true;
    }

    bool GameLogic::SelectPiece(GameState^ state, PieceType type)
    {
        if (state == nullptr || state->Result != GameResult::Running)
        {
            return false;
        }

        state->SelectedPiece = nullptr;

        GamePiece^ piece = gcnew GamePiece();

        piece->Id = state->NextPieceId++;
        piece->Type = type;
        piece->Status = PieceStatus::Selected;
        piece->Y = 0;

        array<CellPosition>^ shape = GetShape(piece);

        int maxX = 0;

        for each (CellPosition cell in shape)
        {
            if (cell.X > maxX)
            {
                maxX = cell.X;
            }    
        }

        int pieceWidth = maxX + 1;
        if (pieceWidth > state->Settings->BoardWidth) return false;

        piece->X = (state->Settings->BoardWidth - pieceWidth) / 2;

        // Пока не записываем выбранную фигуру в матрицу.
        state->SelectedPiece = piece;

        return true;
    }

    bool GameLogic::MoveSelected(GameState^ state, int offsetX)
    {
        if (state == nullptr || state->Result != GameResult::Running || state->SelectedPiece == nullptr)
        {
            return false;
        }

        GamePiece^ piece = state->SelectedPiece;

        int newX = piece->X + offsetX;

        if (!CanPlace(state, piece, newX, piece->Y)) return false;

        piece->X = newX;

        return true;
    }

    bool GameLogic::RotateSelected(GameState^ state)
    {
        if (state == nullptr || state->Result != GameResult::Running || state->SelectedPiece == nullptr)
        {
            return false;
        }

        GamePiece^ piece = state->SelectedPiece;

        if (piece->Type == PieceType::O) return true;

        int oldRotation = piece->Rotation;

        piece->Rotation = (piece->Rotation + 1) % 4;

        if (!CanPlace(state, piece, piece->X, piece->Y))
        {
            piece->Rotation = oldRotation;
            return false;
        }

        return true;
    }

    // ---------------------------------------------------------
    // Проверка возможности отправки
    // ---------------------------------------------------------

    bool GameLogic::CanSendSelected(GameState^ state)
    {
        if (state == nullptr ||
            state->Result != GameResult::Running ||
            state->SelectedPiece == nullptr)
        {
            return false;
        }

        if (state->Settings->UsePieceLimit && state->SentPiecesCount >= state->Settings->PieceLimit)
        {
            return false;
        }

        if (state->ActivePieces->Count >= state->Settings->MaxActivePieces)
        {
            return false;
        }

        if (state->EntryGatePiece != nullptr)
        {
            return false;
        }

        if (!CanPlace(state, state->SelectedPiece, state->SelectedPiece->X, state->SelectedPiece->Y))
        {
            return false;
        }

        return true;
    }

    bool GameLogic::SendSelected(GameState^ state)
    {
        if (!CanSendSelected(state)) return false;

        GamePiece^ piece = state->SelectedPiece;

        piece->Status = PieceStatus::Active;
        piece->FallAccumulatorMs = 0;

        WritePieceCells(state, piece);

        state->ActivePieces->Add(piece);

        state->EntryGatePiece = piece;
        state->SelectedPiece = nullptr;

        state->SentPiecesCount++;

        return true;
    }

    // ---------------------------------------------------------
    // Проверка входа фигуры в игровую область
    // ---------------------------------------------------------

    bool GameLogic::IsFullyEntered(GameState^ state, GamePiece^ piece)
    {
        array<CellPosition>^ shape = GetPieceCells(state, piece);

        for each (CellPosition cell in shape)
        {
            int y = piece->Y + cell.Y;
            if (y < state->Settings->SpawnRows) return false;
        }

        return true;
    }

    void GameLogic::UpdateEntryGate(GameState^ state)
    {
        if (state->EntryGatePiece == nullptr) return;

        if (state->EntryGatePiece->Status != PieceStatus::Active)
        {
            state->EntryGatePiece = nullptr;
            return;
        }

        if (IsFullyEntered(state, state->EntryGatePiece))
        {
            state->EntryGatePiece = nullptr;
        }
    }

    // ---------------------------------------------------------
    // Проверка, должна ли фигура остановиться
    // ---------------------------------------------------------

    std::pair<bool, bool> GameLogic::IsBlockedBelow(GameState^ state, GamePiece^ piece)
    {
        array<CellPosition>^ figureCells = GetPieceCells(state, piece);

        bool blockedByFixed = false;
        bool blockedByActive = false;

        for each (CellPosition cell in figureCells)
        {
            int x = piece->X + cell.X;
            int y = piece->Y + cell.Y + 1;

            if (y >= state->Settings->VisualBoardHeight)
            {
                blockedByFixed = true;
                break;
            }

            GamePiece^ owner = state->Cells[x][y]->Owner;

            if (owner == nullptr || owner == piece) continue;

            if (owner->Status == PieceStatus::Fixed)
            {
                blockedByFixed = true;
                break;
            }
            else
            {
                blockedByActive = true;
            }
        }

        std::pair<bool, bool> returnData;
        returnData.first = blockedByFixed;
        returnData.second = blockedByActive;

        return returnData;
    }

    // ---------------------------------------------------------
    // Закрепление фигуры
    // ---------------------------------------------------------

    void GameLogic::LockPiece(GameState^ state, GamePiece^ piece)
    {
        array<CellPosition>^ shape = GetPieceCells(state, piece);

        bool outsideGameArea = false;

        for each (CellPosition cell in shape)
        {
            int y = piece->Y + cell.Y;
            if (y < state->Settings->SpawnRows)
            {
                outsideGameArea = true;
                break;
            }
        }

        piece->Status = PieceStatus::Fixed;

        if (state->EntryGatePiece == piece)
        {
            state->EntryGatePiece = nullptr;
        }

        if (outsideGameArea)
        {
            state->Result = GameResult::Won;
            return;
        }

        if (state->Settings->ClearCompletedRows)
        {
            ClearCompletedRows(state);
        }

        ResetAIPriorities(state);
    }

    // ---------------------------------------------------------
    // Очистка заполненных рядов
    // ---------------------------------------------------------

    void GameLogic::ClearCompletedRows(GameState^ state)
    {
        if (state->RowsToAnimate->Count > 0) return;

        int width = state->Settings->BoardWidth;
        int bottomY = state->Settings->VisualBoardHeight - 1;

        for (int y = state->Settings->SpawnRows; y <= bottomY; y++)
        {
            bool fullRow = true;

            for (int x = 0; x < width; x++)
            {
                GamePiece^ owner = state->Cells[x][y]->Owner;

                if (owner == nullptr || owner->Status != PieceStatus::Fixed)
                {
                    fullRow = false;
                    break;
                }
            }

            if (fullRow)
            {
                state->RowsToAnimate->Add(y);
            }
        }
    }

    void GameLogic::ApplyCompletedRows(GameState^ state)
    {
        if (state->RowsToAnimate->Count == 0) return;

        int width = state->Settings->BoardWidth;
        int topY = state->Settings->SpawnRows;
        int bottomY = state->Settings->VisualBoardHeight - 1;

        for each (GamePiece ^ piece in state->ActivePieces)
        {
            array<CellPosition>^ figureCells = GetPieceCells(state, piece);

            int maxY = piece->Y;

            for each (CellPosition cell in figureCells)
            {
                if (piece->Y + cell.Y > maxY)
                {
                    maxY = piece->Y + cell.Y;
                }    
            }

            for each (int clearedY in state->RowsToAnimate)
            {
                if (maxY < clearedY)
                {
                    piece->Y++;
                }
            }
        }

        if (state->SelectedPiece != nullptr)
        {
            GamePiece^ piece = state->SelectedPiece;
            array<CellPosition>^ shape = GetShape(piece);

            int maxY = piece->Y;

            for each (CellPosition cell in shape)
            {
                if (piece->Y + cell.Y > maxY)
                {
                    maxY = piece->Y + cell.Y;
                }
            }

            for each (int clearedY in state->RowsToAnimate)
            {
                if (maxY < clearedY)
                {
                    piece->Y++;
                }
            }
        }

        for (int x = 0; x < width; x++)
        {
            int writeY = bottomY;

            for (int readY = bottomY; readY >= topY; readY--)
            {
                if (state->RowsToAnimate->Contains(readY)) continue;

                GamePiece^ owner = state->Cells[x][readY]->Owner;

                if (owner != nullptr && owner->Status == PieceStatus::Fixed)
                {
                    state->Cells[x][writeY]->Owner = owner;
                    writeY--;
                }
            }

            while (writeY >= topY)
            {
                state->Cells[x][writeY]->Owner = nullptr;
                writeY--;
            }
        }

        state->RowsToAnimate->Clear();
    }

    // ---------------------------------------------------------
    // Проверка завершения игры
    // ---------------------------------------------------------

    void GameLogic::EvaluateEndConditions(GameState^ state)
    {
        if (state->Result != GameResult::Running) return;

        if (state->Settings->UsePieceLimit && state->SentPiecesCount >= state->Settings->PieceLimit && state->ActivePieces->Count == 0)
        {
            state->Result = GameResult::Lost;
        }
    }

    // ---------------------------------------------------------
    // Основное обновление физики
    // ---------------------------------------------------------

    void GameLogic::Update(GameState^ state, int deltaMilliseconds)
    {
        if (state == nullptr || state->Result != GameResult::Running || deltaMilliseconds <= 0)
        {
            return;
        }

        ApplyCompletedRows(state);

        state->ElapsedTimeMilliseconds += deltaMilliseconds;

        if (state->Settings->UseTimeLimit)
        {
            long long timeLimit = (long long)state->Settings->TimeLimitSeconds * 1000;

            if (state->ElapsedTimeMilliseconds >= timeLimit)
            {
                state->Result = GameResult::Lost;
                return;
            }
        }

        UpdateEntryGate(state);

        int fallInterval = Math::Max(1, state->Settings->FallIntervalMilliseconds);

        // Обновляем активные фигуры с конца списка, чтобы безопасно удалять закрепившиеся фигуры.
        for (int i = state->ActivePieces->Count - 1; i >= 0; i--)
        {
            GamePiece^ piece = state->ActivePieces[i];

            UpdateAI(state, piece, deltaMilliseconds);

            piece->FallAccumulatorMs += deltaMilliseconds;

            while (piece->FallAccumulatorMs >= fallInterval && piece->Status == PieceStatus::Active && state->Result == GameResult::Running)
            {
                std::pair<bool, bool> blocked = IsBlockedBelow(state, piece);

                bool blockedByFixed = blocked.first, blockedByActive = blocked.second;

                if (blockedByFixed)
                {
                    LockPiece(state, piece);
                    state->ActivePieces->RemoveAt(i);
                    UpdateEntryGate(state);
                    break;
                }

                if (blockedByActive)
                {
                    piece->FallAccumulatorMs = 0;
                    break;
                }

                MovePiece(state, piece, piece->X, piece->Y + 1);

                blockedByFixed = IsBlockedBelow(state, piece).first;
                if (blockedByFixed) {
                    LockPiece(state, piece);
                    state->ActivePieces->RemoveAt(i);
                    UpdateEntryGate(state);
                    break;
                }

                piece->FallAccumulatorMs -= fallInterval;
                UpdateEntryGate(state);
            }

            if (state->Result != GameResult::Running) return;
        }

        EvaluateEndConditions(state);
    }

    // ---------------------------------------------------------
    // NPC функции
    // ---------------------------------------------------------

    AIParameters GameLogic::GetAIParameters(AIDifficulty difficulty)
    {
        AIParameters parameters;

        switch (difficulty)
        {
        case AIDifficulty::Easy:
            parameters.ThinkingIntervalMs = 1000;
            parameters.MoveIntervalMs = 350;
            parameters.FullEvaluationChance = 15;
            break;

        case AIDifficulty::Medium:
            parameters.ThinkingIntervalMs = 600;
            parameters.MoveIntervalMs = 200;
            parameters.FullEvaluationChance = 50;
            break;

        case AIDifficulty::Hard:
            parameters.ThinkingIntervalMs = 300;
            parameters.MoveIntervalMs = 100;
            parameters.FullEvaluationChance = 100;
            break;
        }

        return parameters;
    }


    bool GameLogic::CanPlaceCells(GameState^ state, GamePiece^ piece, array<CellPosition>^ cells, int newX, int newY)
    {
        for each (CellPosition cell in cells)
        {
            int x = newX + cell.X;
            int y = newY + cell.Y;

            if (x < 0 || x >= state->Settings->BoardWidth) return false;

            if (y < 0 || y >= state->Settings->VisualBoardHeight) return false;

            GamePiece^ owner = state->Cells[x][y]->Owner;

            if (owner != nullptr && owner != piece) return false;
        }

        return true;
    }

    List<int>^ GameLogic::GetPossiblePositions(GameState^ state, GamePiece^ piece, array<CellPosition>^ cells)
    {
        List<int>^ positions = gcnew List<int>();

        int minX = Int32::MaxValue;
        int maxX = Int32::MinValue;

        for each (CellPosition cell in cells)
        {
            minX = Math::Min(minX, cell.X);
            maxX = Math::Max(maxX, cell.X);
        }

        int firstX = -minX;
        int lastX = state->Settings->BoardWidth - 1 - maxX;

        for (int x = firstX; x <= lastX; x++)
        {
            if (CanPlaceCells(state, piece, cells, x, piece->Y))
            {
                positions->Add(x);
            }
        }

        return positions;
    }


    int GameLogic::FindLandingY(GameState^ state, GamePiece^ piece, array<CellPosition>^ cells, int targetX)
    {
        int y = piece->Y;

        while (CanPlaceCells(state, piece, cells, targetX, y + 1))
        {
            y++;
        }

        return y;
    }

    int GameLogic::ChooseNearestPosition(GameState^ state, GamePiece^ piece, array<CellPosition>^ cells, List<int>^ positions)
    {
        if (positions->Count == 0)
        {
            return piece->X;
        }

        int bestX = positions[0];
        double bestScore = Double::NegativeInfinity;

        for each (int x in positions)
        {
            int landingY = FindLandingY(state, piece, cells, x);

            double positionScore = EvaluatePosition(state, piece, cells, x, landingY);

            int distance = Math::Abs(x - piece->X);

            double score = positionScore - distance * 15.0;

            if (score > bestScore)
            {
                bestScore = score;
                bestX = x;
            }
        }

        return bestX;
    }

    array<int>^ GameLogic::CalculateBoardMetrics(array<array<bool>^>^ occupied, int width, int height)
    {
        // [0] — заполненные строки
        // [1] — пустоты
        // [2] — суммарная высота столбцов
        // [3] — высота самого высокого столбца

        array<int>^ metrics = gcnew array<int>(4);

        int completedRows = 0, holes = 0, aggregateHeight = 0, maxHeight = 0;

        for (int y = 0; y < height; y++)
        {
            bool full = true;

            for (int x = 0; x < width; x++)
            {
                if (!occupied[x][y])
                {
                    full = false;
                    break;
                }
            }

            if (full)
            {
                completedRows++;
            }
        }

        for (int x = 0; x < width; x++)
        {
            int firstOccupiedY = -1;

            for (int y = 0; y < height; y++)
            {
                if (occupied[x][y])
                {
                    firstOccupiedY = y;
                    break;
                }
            }

            if (firstOccupiedY == -1) continue;

            int columnHeight = height - firstOccupiedY;

            aggregateHeight += columnHeight;
            maxHeight = Math::Max(maxHeight, columnHeight);

            for (int y = firstOccupiedY + 1; y < height; y++)
            {
                if (!occupied[x][y])
                {
                    holes++;
                }
            }
        }

        metrics[0] = completedRows;
        metrics[1] = holes;
        metrics[2] = aggregateHeight;
        metrics[3] = maxHeight;

        return metrics;
    }
    double GameLogic::EvaluatePosition(GameState^ state, GamePiece^ piece, array<CellPosition>^ cells, int targetX, int landingY)
    {
        int width = state->Settings->BoardWidth;
        int height = state->Settings->BoardHeight;
        int spawnRows = state->Settings->SpawnRows;

        array<array<bool>^>^ occupied = gcnew array<array<bool>^>(width);

        for (int x = 0; x < width; x++)
        {
            occupied[x] = gcnew array<bool>(height);

            for (int y = 0; y < height; y++)
            {
                GamePiece^ owner = state->Cells[x][y + spawnRows]->Owner;
                occupied[x][y] = owner != nullptr && owner != piece;
            }
        }

        array<int>^ before = CalculateBoardMetrics(occupied, width, height);

        // Размещаем фигуру в виртуальном поле
        for each (CellPosition cell in cells)
        {
            int x = targetX + cell.X;
            int y = landingY + cell.Y - spawnRows;

            if (x < 0 || x >= width || y < 0 || y >= height)
            {
                continue;
            }

            occupied[x][y] = true;
        }

        // Оцениваем поле после размещения
        array<int>^ after = CalculateBoardMetrics(occupied, width, height);

        // Изменение состояния поля
        int rowDifference = after[0] - before[0];
        int holeDifference = after[1] - before[1];
        int heightDifference = after[2] - before[2];
        int maxHeightDifference = after[3] - before[3];

        double score = 0;

        if (state->Settings->ClearCompletedRows)
        {
            score += rowDifference * 10000.0;
        }

        // Штраф за появление новых пустот
        score -= holeDifference * 1000.0;
        // Штраф за увеличение общей высоты
        score -= heightDifference * 10.0;
        // Дополнительный штраф за увеличение самого высокого столбца
        score -= maxHeightDifference * 100.0;

        return score;
    }

    int GameLogic::ChooseBestPosition(GameState^ state, GamePiece^ piece, array<CellPosition>^ cells, List<int>^ positions)
    {
        if (positions->Count == 0) return piece->X;

        int bestX = positions[0];
        double bestScore = Double::NegativeInfinity;

        for each (int x in positions)
        {
            int landingY = FindLandingY(state, piece, cells, x);

            double score = EvaluatePosition(state, piece, cells, x, landingY);

            score -= Math::Abs(x - piece->X) * 0.01;

            if (score > bestScore)
            {
                bestScore = score;
                bestX = x;
            }
        }

        return bestX;
    }


    void GameLogic::ResetAIPriorities(GameState^ state)
    {
        if (state == nullptr) return;

        for each (GamePiece ^ piece in state->ActivePieces)
        {
            if (piece == nullptr || piece->Status != PieceStatus::Active)
            {
                continue;
            }

            piece->AITargetX = piece->X;
            piece->AIHasTarget = false;

            piece->AIThinkingAccumulatorMs = 0;
        }
    }

    void GameLogic::UpdateAI(GameState^ state, GamePiece^ piece, int deltaMilliseconds)
    {
        if (state == nullptr || piece == nullptr || piece->Status != PieceStatus::Active)
        {
            return;
        }

        AIParameters parameters = GetAIParameters(state->Settings->Difficulty);

        if (!piece->AIHasTarget)
        {
            piece->AIThinkingAccumulatorMs += deltaMilliseconds;

            if (piece->AIThinkingAccumulatorMs < parameters.ThinkingIntervalMs)
            {
                return;
            }

            array<CellPosition>^ cells = GetPieceCells(state, piece);

            if (cells == nullptr || cells->Length == 0) return;

            List<int>^ positions = GetPossiblePositions(state, piece, cells);

            if (positions->Count == 0) return;

            int chance = state->AIRandom->Next(100);

            if (chance < parameters.FullEvaluationChance)
            {
                piece->AITargetX = ChooseBestPosition(state, piece, cells, positions);
            }
            else
            {
                piece->AITargetX = ChooseNearestPosition(state, piece, cells, positions);
            }

            piece->AIHasTarget = true;

            piece->AIMoveAccumulatorMs = 0;

            return;
        }

        if (piece->X == piece->AITargetX) return;
        piece->AIMoveAccumulatorMs += deltaMilliseconds;

        while (piece->AIMoveAccumulatorMs >= parameters.MoveIntervalMs)
        {
            piece->AIMoveAccumulatorMs -= parameters.MoveIntervalMs;
            if (piece->X == piece->AITargetX)
                break;

            int direction = piece->AITargetX > piece->X ? 1 : -1;

            int newX = piece->X + direction;

            array<CellPosition>^ cells = GetPieceCells(state, piece);

            if (cells == nullptr || cells->Length == 0)
                break;

            if (!CanPlaceCells(state, piece, cells, newX, piece->Y))
            {
                break;
            }

            MovePiece(state, piece, newX, piece->Y);
        }
    }
}
