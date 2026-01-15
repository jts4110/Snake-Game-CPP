#include "GamePanel.h"
#include "wx/dcbuffer.h"

// Event table connects events (paint, timer, key press)
wxBEGIN_EVENT_TABLE(GamePanel, wxPanel)

// Called when the panel needs to be redrawn
EVT_PAINT(GamePanel::OnPaint)      

// Called each timer tick
EVT_TIMER(wxID_ANY, GamePanel::OnTimer) 

// Called when a key is pressed
EVT_KEY_DOWN(GamePanel::OnKeyDown)
EVT_SIZE(GamePanel::OnSize)
wxEND_EVENT_TABLE()


// Constructor
// Initializes default game values, creates the timer, loads saved settings,
// and prepares the game for user input.
GamePanel::GamePanel(wxWindow* parent) : wxPanel(parent), gameTimer(nullptr)
{

	
	SetBackgroundStyle(wxBG_STYLE_PAINT);

	cols = 20;
	rows = 20;


	gameSpeed = 120;

	// Default colors
	gridColor = *wxLIGHT_GREY;
	backgroundColor = *wxBLACK;
	snakeColor = *wxGREEN;
	foodColor = *wxRED;

	wxSize size = GetClientSize();
	cellSize = std::min(size.GetWidth() / cols, size.GetHeight() / rows);

	showGrid = true;
	showHUD = true;

	// Start with single segment snake in the center of the board
	snake.clear();
	snake.push_back(wxPoint(cols / 2, rows / 2));

	// Timer for the game loop
	gameTimer = new wxTimer(this);

	// Elapsed time tracker
	stopwatch.Start();

	// Spawn food
	SpawnFood();

	// Detect keyboard input
	SetFocus();

	direction = DIR_RIGHT;

	// Load saved settings (board size, speed, colors, view options).
	LoadSettings("settings.txt");

	// Load high scores
	highScores.Load();

}

// Destructor
GamePanel::~GamePanel()
{

	highScores.Save();

	if (gameTimer)
	{

		// Stop the timer before deleting
		gameTimer->Stop();

		// Free up memory
		delete gameTimer;

		gameTimer = nullptr;

	}

}

void GamePanel::OnSize(wxSizeEvent& event)
{

	wxSize size = GetClientSize();

	cellWidth = size.GetWidth() / cols;
	cellHeight = size.GetHeight() / rows;

	Refresh();
	event.Skip();

}

void GamePanel::ToggleGrid()
{

	showGrid = !showGrid;
	Refresh();

}

void GamePanel::ToggleHUD()
{

	showHUD = !showHUD;
	Refresh();

}

void GamePanel::StartGame()
{

	// Move snake at game speed
	gameTimer->Start(gameSpeed);

}

void GamePanel::SetGameSpeed(int ms)
{

	gameSpeed = ms;
	if (gameTimer->IsRunning())
	{

		gameTimer->Start(gameSpeed);

	}

}

void GamePanel::SetBoardSize(int r, int c)
{

	rows = r;
	cols = c;

	ResetGame();
	Refresh();

}

void GamePanel::PauseGame()
{

	gameTimer->Stop();

}

void GamePanel::StepOnce()
{

	MoveSnake();

	// redraw after movement
	Refresh(); 

}

void GamePanel::ResetGame()
{

	gameTimer->Stop();

	snake.clear();

	// Reset snake to random location
	snake.push_back(wxPoint(rand() % cols, rand() % rows));

	direction = DIR_RIGHT;
	score = 0;
	stopwatch.Start();
	SpawnFood();


	Refresh();

}

// Paint event handler.
// Draws the background, grid, snake, and food.
void GamePanel::OnPaint(wxPaintEvent& event)
{

	// Prevent flickering when panel is redrawn
	wxAutoBufferedPaintDC dc(this);
	
	dc.SetBrush(wxBrush(backgroundColor));
	dc.SetPen(*wxTRANSPARENT_PEN);
	dc.DrawRectangle(GetClientRect());

	wxSize size = GetClientSize();

	if (showGrid)
	{

		DrawGrid(dc);

	}

	DrawSnake(dc);

	// Draw food
	dc.SetBrush(wxBrush(foodColor));
	dc.SetPen(*wxTRANSPARENT_PEN);
	dc.DrawRectangle(food.x * cellWidth, food.y * cellHeight, cellWidth, cellHeight);

}

// Saves the current game state to a file.
// Includes grid size, food position, and snake segments.
void GamePanel::SaveToFile(const wxString& path)
{

	std::ofstream out(path.ToStdString());

	if (!out)
	{

		return;

	}

	out << cols << " " << rows << "\n";
	out << food.x << " " << food.y << "\n";
	out << snake.size() << "\n";

	for (auto& segment : snake)
	{

		out << segment.x << " " << segment.y << "\n";

	}

}

// Loads a saved game from a file.
// If resizeGrid is true, the board size is updated to match the file.
void GamePanel::LoadFromFile(const wxString& path, bool resizeGrid)
{

	std::ifstream in(path.ToStdString());

	if (!in)
	{

		return;

	}

	int fileCols, fileRows;
	in >> fileCols >> fileRows;

	if (resizeGrid)
	{

		cols = fileCols;
		rows = fileRows;

	}

	in >> food.x >> food.y;

	int length;
	in >> length;

	snake.clear();
	for (int i = 0; i < length; i++)
	{

		int x, y;
		in >> x >> y;
		snake.push_back(wxPoint(x, y));

	}

	Refresh();

}


// Called automatically each time the timer fires.
// Advances the game by one step and redraws the board.
void GamePanel::OnTimer(wxTimerEvent& event)
{

	MoveSnake();
	Refresh();

}

// Key press handler
void GamePanel::OnKeyDown(wxKeyEvent& event)
{

	int key = event.GetKeyCode();

	// TEMP: Log arrow key presses to test input
	switch (key)
	{

	case WXK_UP:
	case 'W':
	case 'w':

		if (direction != DIR_DOWN)
		{

			direction = DIR_UP;

		}
		break;

	case WXK_DOWN:
	case 'S':
	case 's':

		if (direction != DIR_UP)
		{

			direction = DIR_DOWN;

		}
		break;

	case WXK_LEFT:
	case 'A':
	case 'a':

		if (direction != DIR_RIGHT)
		{

			direction = DIR_LEFT;

		}
		break;

	case WXK_RIGHT:
	case 'D':
	case 'd':

		if (direction != DIR_LEFT)
		{

			direction = DIR_RIGHT;

		}
		break;


	}

}

// Draws the grid lines that separate each cell.
// The grid can be toggled on and off from the View menu.
void GamePanel::DrawGrid(wxDC& dc)
{

	dc.SetPen(wxPen(gridColor, 1));

	// Vertical lines
	for (int c = 0; c <= cols; c++)
	{

		dc.DrawLine(c * cellWidth, 0, c * cellWidth, rows * cellHeight);

	}

	// Horizontal lines
	for (int r = 0; r <= rows; r++)
	{

		dc.DrawLine(0, r * cellHeight, cols * cellWidth, r * cellHeight);

	}

}

// Draws all segments of the snake using the current snake color.
void GamePanel::DrawSnake(wxDC& dc)
{

	// Draw head
	dc.SetBrush(wxBrush(snakeColor));
	dc.SetPen(*wxTRANSPARENT_PEN);

	for (size_t i = 0; i < snake.size(); i++)
	{

		dc.DrawRectangle(snake[i].x * cellWidth, snake[i].y * cellHeight, cellWidth, cellHeight);

	}

}

// Moves the snake in the current direction.
// Handles wall collisions, self collisions, food pickup, and score updates.
void GamePanel::MoveSnake()
{

	wxPoint newHead = snake[0];
	
	// Move head
	switch (direction)
	{

	case DIR_UP:

		newHead.y--;

		break;

	case DIR_DOWN:

		newHead.y++;

		break;

	case DIR_LEFT:

		newHead.x--;

		break;

	case DIR_RIGHT:

		newHead.x++;

		break;

	}

	// Wall Collision
	if (newHead.x < 0 || newHead.x >= cols || newHead.y < 0 || newHead.y >= rows)
	{

		HandleGameOver();

		return;

	}

	// Self Collision
	for (size_t i = 0; i < snake.size(); i++)
	{

		if (snake[i] == newHead)
		{

			HandleGameOver();

			return;

		}

	}

	// Add new head
	snake.insert(snake.begin(), newHead);

	// Check food collision
	if (newHead == food)
	{

		score++;
		SpawnFood();

	}
	else
	{

		// Normal movement, remove tail
		snake.pop_back();

	}

	// Update status bar score
	UpdateStatusBar();

}

// Updates the status bar with current game information.
// Can be toggled on and off from the View menu.
void GamePanel::UpdateStatusBar()
{

	wxFrame* frame = (wxFrame*)GetParent();

	if (!frame)
	{

		return;

	}

	wxString dirText;

	// Snake direaction
	switch (direction)
	{

	case DIR_UP:

		dirText = "Up";

		break;

	case DIR_DOWN:

		dirText = "Down";

		break;

	case DIR_LEFT:

		dirText = "Left";

		break;

	case DIR_RIGHT:

		dirText = "Right";

		break;

	}

	// Elapsed time played
	long elapsedSeconds = stopwatch.Time() / 1000;

	wxString status;

	status << "Score: " << score << " | Length: " << snake.size() << " | Direction: " << dirText << " | Time: " << elapsedSeconds << "s";

	if (showHUD)
	{

		frame->SetStatusText(status);

	}
	else
	{

		frame->SetStatusText("");

	}

}

void GamePanel::SpawnFood()
{

	bool valid = false;

	while (!valid)
	{

		int fx = rand() % cols;
		int fy = rand() % rows;

		wxPoint candidate(fx, fy);
		valid = true;

		for (size_t i = 0; i < snake.size(); i++)
		{

			if (snake[i] == candidate)
			{

				valid = false;
				break;

			}

		}

		if (valid)
		{

			food = candidate;

		}

	}

}

void GamePanel::SetGridColor(const wxColour& color)
{

	gridColor = color;
	Refresh();

}

void GamePanel::SetBackgroundColor(const wxColour& color)
{

	backgroundColor = color;
	Refresh();

}

void GamePanel::SetSnakeColor(const wxColour& color)
{

	snakeColor = color;
	Refresh();

}

void GamePanel::SetFoodColor(const wxColour& color)
{

	foodColor = color;
	Refresh();

}

// Saves user settings to a text file so they persist between runs.
// Includes board size, game speed, colors, and view options.
void GamePanel::SaveSettings(const wxString& path)
{

	std::ofstream out(path.ToStdString());

	if (!out)
	{

		return;

	}

	// Save grid size
	out << "GRID_SIZE " << cols << " " << rows << "\n";

	// Save game speed
	if (gameTimer)
	{

		out << "SPEED " << gameTimer->GetInterval() << "\n";

	}

	out << "BACKGROUND " << backgroundColor.Red() << " " << backgroundColor.Green() << " " << backgroundColor.Blue() << "\n";

	out << "SNAKE " << snakeColor.Red() << " " << snakeColor.Green() << " " << snakeColor.Blue() << "\n";

	out << "FOOD " << foodColor.Red() << " " << foodColor.Green() << " " << foodColor.Blue() << "\n";

	out << "GRID " << gridColor.Red() << " " << gridColor.Green() << " "<< gridColor.Blue() << "\n";

	out << "SHOW_GRID " << (showGrid ? 1 : 0) << "\n";

	out << "SHOW_HUD " << (showHUD ? 1 : 0) << "\n";

}

// Loads user settings from a text file.
// Applies values without starting the game automatically.
void GamePanel::LoadSettings(const wxString& path)
{

	std::ifstream in(path.ToStdString());

	if (!in)
	{

		return;

	}

	std::string label;

	while (in >> label)
	{

		if (label == "BACKGROUND")
		{

			int r, g, b;
			in >> r >> g >> b;
			backgroundColor = wxColour(r, g, b);

		}
		else if (label == "GRID_SIZE")
		{

			in >> cols >> rows;

		}
		else if (label == "SPEED")
		{

			int speed;
			in >> speed;
			gameSpeed = speed;

		}
		else if (label == "SNAKE")
		{

			int r, g, b;
			in >> r >> g >> b;
			snakeColor = wxColour(r, g, b);

		}
		else if (label == "FOOD")
		{

			int r, g, b;
			in >> r >> g >> b;
			foodColor = wxColour(r, g, b);

		}
		else if (label == "GRID")
		{

			int r, g, b;
			in >> r >> g >> b;
			gridColor = wxColour(r, g, b);

		}
		else if (label == "SHOW_GRID")
		{

			int value;
			in >> value;
			showGrid = (value == 1);

		}
		else if (label == "SHOW_HUD")
		{

			int value;
			in >> value;
			showHUD = (value == 1);

		}

	}

	Refresh();

}

void GamePanel::HandleGameOver()
{

	gameTimer->Stop();

	if (highScores.IsHighScore(score))
	{

		wxTextEntryDialog dlg(this, "New High Score! Enter your name:", "High Score", "Player");

		if (dlg.ShowModal() == wxID_OK)
		{

			wxString name = dlg.GetValue();

			if (name.IsEmpty())
			{

				name = "Player";

			}

			highScores.AddScore(name, score);

		}

	}

	wxMessageBox("Game Over!", "Game Over");

}

HighScoreManager& GamePanel::GetHighScores()
{

	return highScores;

}