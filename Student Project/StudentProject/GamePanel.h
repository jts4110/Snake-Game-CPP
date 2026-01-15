#pragma once

#include "wx/wx.h"
#include "wx/timer.h"
#include "HighScoreManager.h"
#include "HighScore.h"
#include <wx/colordlg.h>
#include <fstream>
#include <vector>



class GamePanel : public wxPanel
{

public:

	// Constructor
	GamePanel(wxWindow* parent);

	// Deconstructor
	~GamePanel();

	// Methods called from the toolbar
	void StartGame();

	void PauseGame();

	void StepOnce();

	void ResetGame();

	void ToggleGrid();

	void ToggleHUD();

	void SaveToFile(const wxString& path);

    void LoadFromFile(const wxString& path, bool resizeGrid);

	void SetGridColor(const wxColour& color);

	void SetBackgroundColor(const wxColour& color);

	void SetSnakeColor(const wxColour& color);

	void SetFoodColor(const wxColour& color);

	void SaveSettings(const wxString& path);

	void LoadSettings(const wxString& path);

	void SetGameSpeed(int ms);

	void SetBoardSize(int r, int c);

	HighScoreManager& GetHighScores();


private:

	HighScoreManager highScores;

	// Timer to control the game loop
	wxTimer* gameTimer;

	// Game colors
	wxColour gridColor;
	wxColour backgroundColor;
	wxColour snakeColor;
	wxColour foodColor;

	// Grid size
	int cellSize;
	int cols;
	int rows;
	int offsetX;
	int offsetY;
	int cellWidth;
	int cellHeight;

	int gameSpeed;

	// View toggles
	bool showGrid;
	bool showHUD;

	// Direction enum
	enum Direction 
	{ 
		DIR_UP, 
		DIR_DOWN, 
		DIR_LEFT, 
		DIR_RIGHT 
	};

	Direction direction;

	// Snake as a vector of grid positions
	std::vector<wxPoint> snake;

	// Sore
	int score;

	void OnSize(wxSizeEvent& event);

	// Game Logic
	void MoveSnake();

	// Drawing
	void DrawGrid(wxDC& dc);

	void DrawSnake(wxDC& dc);

	void UpdateStatusBar(); 

	// Tracking elapsed time
	wxStopWatch stopwatch;


	// Paint event - draws the game each frame
	void OnPaint(wxPaintEvent& event);

	// Timer event - called every tick of the timer to update the game
	void OnTimer(wxTimerEvent& event);

	// Keyboard event - handles arrow key input for the snake
	void OnKeyDown(wxKeyEvent& event);

	// Food spawn
	wxPoint food;

	void SpawnFood();

	void HandleGameOver();

	wxDECLARE_EVENT_TABLE();

};

