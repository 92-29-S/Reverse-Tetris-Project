
#pragma once

#include <utility>

using namespace System;
using namespace System::Collections::Generic;

namespace Project19
{
    public enum class PieceType
    {
        I,
        O,
        T,
        L,
        J,
        S,
        Z
    };

    public enum class AIDifficulty
    {
        Easy,
        Medium,
        Hard
    };

    public value struct AIParameters
    {
        int ThinkingIntervalMs;
        int MoveIntervalMs;
        int FullEvaluationChance;
    };

    public enum class PieceStatus
    {
        Selected,
        Active,
        Fixed
    };

    public enum class GameResult
    {
        Running,
        Won,
        Lost
    };

    public value struct CellPosition
    {
        int X;
        int Y;

        CellPosition(int x, int y)
        {
            X = x;
            Y = y;
        }
    };

    public ref class GamePiece
    {
    public:
        int Id;
        PieceType Type;

        int X;
        int Y;

        int Rotation; // 0, 1, 2 или 3

        PieceStatus Status;

        long long FallAccumulatorMs;

        long long AIThinkingAccumulatorMs;
        long long AIMoveAccumulatorMs;

        int AITargetX;
        bool AIHasTarget;

        GamePiece();
    };


    public ref class BoardCell
    {
    public:
        GamePiece^ Owner;

        BoardCell();
    };

    public ref class GameSettings
    {
    public:
        int BoardWidth;
        int BoardHeight;

        int SpawnRows;

        int MaxActivePieces;

        bool UseTimeLimit;
        int TimeLimitSeconds;

        bool UsePieceLimit;
        int PieceLimit;

        bool ClearCompletedRows;

        AIDifficulty Difficulty;

        int FallIntervalMilliseconds;

        property int VisualBoardHeight
        {
            int get()
            {
                return SpawnRows + BoardHeight;
            }
        }

        GameSettings();
    };

    public ref class GameState
    {
    public:
        GameSettings^ Settings;

        array<array<BoardCell^>^>^ Cells;

        List<GamePiece^>^ ActivePieces;

        GamePiece^ SelectedPiece;

        GamePiece^ EntryGatePiece;

        List<int>^ RowsToAnimate;

        Random^ AIRandom;

        GameResult Result;

        int SentPiecesCount;
        long long ElapsedTimeMilliseconds;

        int NextPieceId;

        GameState(GameSettings^ settings);
    };

    public ref class GameLogic abstract sealed
    {
    public:
        static array<CellPosition>^ GetBaseShape(PieceType type);

        static array<CellPosition>^ GetShape(GamePiece^ piece);

        static bool SelectPiece(GameState^ state, PieceType type);

        static bool MoveSelected(GameState^ state, int offsetX);

        static bool RotateSelected(GameState^ state);

        static bool CanSendSelected(GameState^ state);

        static bool SendSelected(GameState^ state);

        static void Update(GameState^ state, int deltaMilliseconds);

        static bool IsFullyEntered(GameState^ state, GamePiece^ piece);

        static std::pair<bool, bool> IsBlockedBelow(GameState^ state, GamePiece^ piece);

        static AIParameters GetAIParameters(AIDifficulty difficulty);

    private:
        static bool CanPlace(GameState^ state, GamePiece^ piece, int newX, int newY);

        static void WritePieceCells(GameState^ state, GamePiece^ piece);

        static array<CellPosition>^ GetPieceCells(GameState^ state, GamePiece^ piece);

        static void ClearPieceCells(GameState^ state, GamePiece^ piece);

        static void MovePiece(GameState^ state, GamePiece^ piece, int newX, int newY);

        static void LockPiece(GameState^ state, GamePiece^ piece);


        static void ApplyCompletedRows(GameState^ state);

        static void ClearCompletedRows(GameState^ state);

        static void UpdateEntryGate(GameState^ state);


        static bool CanPlaceCells(GameState^ state, GamePiece^ piece, array<CellPosition>^ cells, int newX, int newY);

        static List<int>^ GetPossiblePositions(GameState^ state, GamePiece^ piece, array<CellPosition>^ cells);

        static int FindLandingY(GameState^ state, GamePiece^ piece, array<CellPosition>^ cells, int targetX);

        static int ChooseNearestPosition(GameState^ state, GamePiece^ piece, array<CellPosition>^ cells, List<int>^ positions);

        static array<int>^ CalculateBoardMetrics(array<array<bool>^>^ occupied, int width, int height);
        static double EvaluatePosition(GameState^ state, GamePiece^ piece, array<CellPosition>^ cells, int targetX, int landingY);

        static int ChooseBestPosition(GameState^ state, GamePiece^ piece, array<CellPosition>^ cells, List<int>^ positions);

        static void ResetAIPriorities(GameState^ state);

        static void UpdateAI(GameState^ state, GamePiece^ piece, int deltaMilliseconds);


        static void EvaluateEndConditions(GameState^ state);
    };
}
