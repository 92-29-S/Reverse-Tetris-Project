
#pragma once

#include "GameLogic.h"

namespace Project19 {

    public ref class Campaign abstract sealed
    {
    public:
        literal int LevelCount = 8;

        static String^ GetLevelName(int index)
        {
            switch (index)
            {
            case 0: return L"1. Первые шаги";
            case 1: return L"2. Ускорение";
            case 2: return L"3. Узкое поле";
            case 3: return L"4. На время";
            case 4: return L"5. Много фигур";
            case 5: return L"6. Испытание скоростью";
            case 6: return L"7. Почти без места";
            case 7: return L"8. Финальное испытание";
            default: return L"Неизвестный уровень";
            }
        }

        static GameSettings^ CreateSettings(int index)
        {
            GameSettings^ s = gcnew GameSettings();

            // Общие настройки кампании
            s->BoardWidth = 10;
            s->BoardHeight = 20;
            s->SpawnRows = 4;
            s->MaxActivePieces = 3;
            s->UseTimeLimit = false;
            s->TimeLimitSeconds = 120;
            s->UsePieceLimit = false;
            s->PieceLimit = 30;
            s->ClearCompletedRows = true;
            s->Difficulty = AIDifficulty::Easy;
            s->FallIntervalMilliseconds = 700;

            switch (index)
            {
            case 0:
                // Простое знакомство с механикой
                s->MaxActivePieces = 2;
                s->FallIntervalMilliseconds = 900;
                s->Difficulty = AIDifficulty::Easy;
                break;

            case 1:
                // Фигуры падают быстрее
                s->MaxActivePieces = 2;
                s->FallIntervalMilliseconds = 650;
                s->Difficulty = AIDifficulty::Easy;
                break;

            case 2:
                // Меньше пространства по горизонтали
                s->BoardWidth = 8;
                s->FallIntervalMilliseconds = 650;
                s->Difficulty = AIDifficulty::Medium;
                break;

            case 3:
                // Ограничение по времени
                s->UseTimeLimit = true;
                s->TimeLimitSeconds = 180;
                s->FallIntervalMilliseconds = 600;
                s->Difficulty = AIDifficulty::Medium;
                break;

            case 4:
                // Одновременно больше активных фигур
                s->MaxActivePieces = 4;
                s->FallIntervalMilliseconds = 550;
                s->Difficulty = AIDifficulty::Medium;
                break;

            case 5:
                // Быстрое падение и ограничение количества фигур
                s->UsePieceLimit = true;
                s->PieceLimit = 25;
                s->FallIntervalMilliseconds = 400;
                s->Difficulty = AIDifficulty::Hard;
                break;

            case 6:
                // Узкое поле и высокая скорость
                s->BoardWidth = 7;
                s->MaxActivePieces = 4;
                s->FallIntervalMilliseconds = 350;
                s->Difficulty = AIDifficulty::Hard;
                break;

            case 7:
                // Комбинация ограничений
                s->BoardWidth = 7;
                s->BoardHeight = 18;
                s->MaxActivePieces = 5;
                s->UseTimeLimit = true;
                s->TimeLimitSeconds = 150;
                s->UsePieceLimit = true;
                s->PieceLimit = 20;
                s->FallIntervalMilliseconds = 300;
                s->Difficulty = AIDifficulty::Hard;
                break;

            default:
                throw gcnew ArgumentOutOfRangeException("index");
            }

            return s;
        }
    };
}
