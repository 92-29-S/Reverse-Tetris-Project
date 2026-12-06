
#pragma once

#include "GameLogic.h"
#include "CustomChoiceForm.h"
#include "resourcesControl.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace Project19
{
    public ref class LevelForm : public Form
    {
    private:
        Form^ previousWindow;

        GameState^ gameState;

        // Визуальные панели клеток.
        // Индексы соответствуют матрице GameState::Cells.
        array<array<Panel^>^>^ CellPanels;

        Panel^ boardPanel;

        Timer^ gameTimer;

        Label^ statusLabel;
        Label^ timeLabel;
        Label^ piecesLabel;
        Label^ activeLabel;

        Button^ leftButton;
        Button^ rightButton;
        Button^ rotateButton;
        Button^ sendButton;

        int cellSize;

        bool resultShown;
        bool isCustomLevel;

    public:
        LevelForm(Form^ prev_window, GameSettings^ settings);
    protected:
        ~LevelForm();

    private:
        void InitializeComponent();

        Button^ CreateButton(String^ text, int x, int y, int width, int height, EventHandler^ handler);

        Label^ CreateLabel(String^ text, int x, int y, int width, int height);

        void CreateBoard();
        void CreateControls();

        void RefreshBoard();
        void RefreshInformation();

        void timer_Tick(Object^ sender, EventArgs^ e);

        void PieceButton_Click(Object^ sender, EventArgs^ e);

        void leftButton_Click(Object^ sender, EventArgs^ e);
        void rightButton_Click(Object^ sender, EventArgs^ e);
        void rotateButton_Click(Object^ sender, EventArgs^ e);
        void sendButton_Click(Object^ sender, EventArgs^ e);

        void backButton_Click(Object^ sender, EventArgs^ e);
    };
}
