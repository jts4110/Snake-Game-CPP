#include "SnakeFrame.h"
#include "GamePanel.h"
#include <wx/colordlg.h>
#include "HighScoreDialog.h"


wxBEGIN_EVENT_TABLE(SnakeFrame, wxFrame)
EVT_TOOL(TOOLBAR_PLAY_BUTTON, SnakeFrame::OnStart)
EVT_TOOL(TOOLBAR_PAUSE_BUTTON, SnakeFrame::OnPause)
EVT_TOOL(TOOLBAR_NEXT_BUTTON, SnakeFrame::OnNext)
EVT_TOOL(TOOLBAR_TRASH_BUTTON, SnakeFrame::OnClear)
EVT_MENU(ID_MENU_START, SnakeFrame::OnStart)
EVT_MENU(ID_MENU_PAUSE, SnakeFrame::OnPause)
EVT_MENU(ID_MENU_NEXT, SnakeFrame::OnNext)
EVT_MENU(ID_MENU_NEW, SnakeFrame::OnClear)
EVT_MENU(ID_VIEW_GRID, SnakeFrame::OnToggleGrid)
EVT_MENU(ID_VIEW_HUD, SnakeFrame::OnToggleHUD)
EVT_MENU(ID_MENU_SAVE, SnakeFrame::OnSave)
EVT_MENU(ID_MENU_OPEN, SnakeFrame::OnOpen)
EVT_MENU(ID_MENU_IMPORT, SnakeFrame::OnImport)
EVT_MENU(ID_MENU_COLORS, SnakeFrame::OnChooseColors)
EVT_MENU(ID_MENU_SNAKE_COLOR, SnakeFrame::OnSnakeColor)
EVT_MENU(ID_MENU_FOOD_COLOR, SnakeFrame::OnFoodColor)
EVT_MENU(ID_MENU_BG_COLOR, SnakeFrame::OnBackgroundColor)
EVT_CLOSE(SnakeFrame::OnClose)
EVT_MENU(ID_MENU_SPEED, SnakeFrame::OnChooseSpeed)
EVT_MENU(ID_MENU_BOARD_SIZE, SnakeFrame::OnChooseBoardSize)
EVT_MENU(ID_MENU_HIGHSCORES, SnakeFrame::OnHighScores)
wxEND_EVENT_TABLE()

SnakeFrame::SnakeFrame(const wxString& title) : wxFrame(nullptr, wxID_ANY, title, wxDefaultPosition, wxSize(800, 600))
{

	CreateStatusBar();
	SetStatusText("Welcome to Snake!");

	// Toolbar creation
	wxToolBar* toolbar = CreateToolBar();

	// Toolbar icons
	toolbar->AddTool(TOOLBAR_PLAY_BUTTON,  "Start", wxBitmap(play_xpm),  "Start the game");
	toolbar->AddTool(TOOLBAR_PAUSE_BUTTON, "Pause", wxBitmap(pause_xpm), "Pause the game");
	toolbar->AddTool(TOOLBAR_NEXT_BUTTON,  "Next",  wxBitmap(next_xpm),  "Step once");
	toolbar->AddTool(TOOLBAR_TRASH_BUTTON, "Clear", wxBitmap(trash_xpm), "Restart");

	toolbar->Realize();

	// Menu creation
	wxMenu* fileMenu = new wxMenu;
	fileMenu->Append(ID_MENU_NEW, "&New / Clear");
	fileMenu->AppendSeparator();
	fileMenu->Append(wxID_EXIT, "E&xit");

	// File menu
	fileMenu->Append(ID_MENU_NEW, "&New / Clear");
	fileMenu->AppendSeparator();
	fileMenu->Append(ID_MENU_SAVE, "&Save...");
	fileMenu->Append(ID_MENU_OPEN, "&Open...");
	fileMenu->Append(ID_MENU_IMPORT, "&Import...");
	fileMenu->AppendSeparator();
	fileMenu->Append(wxID_EXIT, "E&xit");

	wxMenu* gameMenu = new wxMenu;
	gameMenu->Append(ID_MENU_START, "&Start");
	gameMenu->Append(ID_MENU_PAUSE, "&Pause");
	gameMenu->Append(ID_MENU_NEXT, "&Next");
	gameMenu->AppendSeparator();
	gameMenu->Append(ID_MENU_SPEED, "Speed...");
	gameMenu->AppendSeparator();
	gameMenu->Append(ID_MENU_BOARD_SIZE, "Board Size...");
	gameMenu->AppendSeparator();
	gameMenu->Append(ID_MENU_HIGHSCORES, "High Scores...");

	wxMenu* viewMenu = new wxMenu;
	viewMenu->AppendCheckItem(ID_VIEW_GRID, "Show Grid");
	viewMenu->AppendCheckItem(ID_VIEW_HUD, "Show HUD");
	viewMenu->AppendSeparator();
	viewMenu->Append(ID_MENU_SNAKE_COLOR, "Snake Color...");
	viewMenu->Append(ID_MENU_FOOD_COLOR, "Food Color...");
	viewMenu->Append(ID_MENU_BG_COLOR, "Background Color...");


	viewMenu->Check(ID_VIEW_GRID, true);
	viewMenu->Check(ID_VIEW_HUD, true);

	wxMenuBar* menuBar = new wxMenuBar;
	menuBar->Append(fileMenu, "&File");
	menuBar->Append(gameMenu, "&Game");
	menuBar->Append(viewMenu, "&View");

	SetMenuBar(menuBar);



	// Create GamePanel
	gamePanel = new GamePanel(this);

	// Fill window with GamePanel
	wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
	sizer->Add(gamePanel, 1, wxEXPAND);
	SetSizer(sizer);

}

SnakeFrame::~SnakeFrame()
{

	if (gamePanel)
	{

		gamePanel->SaveSettings("settings.txt");

	}

}

// Starts the game timer
void SnakeFrame::OnStart(wxCommandEvent& event)
{

	if (gamePanel)
	{

		gamePanel->StartGame();

	}

	SetStatusText("Game started.");

}

void SnakeFrame::OnPause(wxCommandEvent& event)
{

	if (gamePanel)
	{

		gamePanel->PauseGame();

	}

	SetStatusText("Game paused.");

}

void SnakeFrame::OnNext(wxCommandEvent& event)
{

	if (gamePanel)
	{

		gamePanel->StepOnce();

	}

	SetStatusText("Step executed.");

}

void SnakeFrame::OnClear(wxCommandEvent& event)
{

	if (gamePanel)
	{

		gamePanel->ResetGame();

	}

	SetStatusText("Board cleared.");

}

void SnakeFrame::OnToggleGrid(wxCommandEvent& event)
{

	if (gamePanel)
	{

		gamePanel->ToggleGrid();

	}

}

void SnakeFrame::OnToggleHUD(wxCommandEvent& event)
{

	if (gamePanel)
	{

		gamePanel->ToggleHUD();

	}

}

void SnakeFrame::OnSave(wxCommandEvent& event)
{

	wxFileDialog dlg(this, "Save Game", "", "", "Text files (*.txt)|*.txt", wxFD_SAVE | wxFD_OVERWRITE_PROMPT);

	if (dlg.ShowModal() == wxID_OK)
	{

		gamePanel->SaveToFile(dlg.GetPath());
		SetStatusText("Game saved.");

	}

}

void SnakeFrame::OnOpen(wxCommandEvent& event)
{

	wxFileDialog dlg(this, "Open Game", "", "", "Text files (*.txt)|*.txt", wxFD_OPEN);

	if (dlg.ShowModal() == wxID_OK)
	{

		gamePanel->LoadFromFile(dlg.GetPath(), true);
		SetStatusText("Game opened.");

	}

}

void SnakeFrame::OnImport(wxCommandEvent& event)
{

	wxFileDialog dlg(this, "Import Game", "", "", "Text files (*.txt)|*.txt", wxFD_OPEN);

	if (dlg.ShowModal() == wxID_OK)
	{

		gamePanel->LoadFromFile(dlg.GetPath(), false);
		SetStatusText("Game imported.");

	}

}

void SnakeFrame::OnChooseColors(wxCommandEvent& event)
{

	if (!gamePanel)
	{

		return;

	}

	wxArrayString choices;
	choices.Add("Background");
	choices.Add("Snake");
	choices.Add("Food");
	choices.Add("Grid");

	wxSingleChoiceDialog choiceDlg(this, "Which color do you want to change?", "Choose Element", choices);

	if (choiceDlg.ShowModal() != wxID_OK)
	{

		return;

	}

	wxColourDialog colorDlg(this);

	if (colorDlg.ShowModal() != wxID_OK)
	{

		return;

	}

	wxColour color = colorDlg.GetColourData().GetColour();

	switch (choiceDlg.GetSelection())
	{

	case 0:
		gamePanel->SetBackgroundColor(color);
		break;

	case 1:
		gamePanel->SetSnakeColor(color);
		break;

	case 2:
		gamePanel->SetFoodColor(color);
		break;

	case 3:
		gamePanel->SetGridColor(color);
		break;

	}

}

void SnakeFrame::OnSnakeColor(wxCommandEvent& event)
{

	wxColourDialog dlg(this);
	if (dlg.ShowModal() == wxID_OK)
	{

		gamePanel->SetSnakeColor(dlg.GetColourData().GetColour());

	}

}

void SnakeFrame::OnFoodColor(wxCommandEvent& event)
{

	wxColourDialog dlg(this);
	if (dlg.ShowModal() == wxID_OK)
	{

		gamePanel->SetFoodColor(dlg.GetColourData().GetColour());

	}

}

void SnakeFrame::OnBackgroundColor(wxCommandEvent& event)
{

	wxColourDialog dlg(this);
	if (dlg.ShowModal() == wxID_OK)
	{

		gamePanel->SetBackgroundColor(dlg.GetColourData().GetColour());

	}

}

// Saves settings automatically when the application closes
void SnakeFrame::OnClose(wxCloseEvent& event)
{

	if (gamePanel)
	{

		gamePanel->SaveSettings("settings.txt");

	}

	event.Skip();

}

// Opens a dialog allowing the user to change the game speed
void SnakeFrame::OnChooseSpeed(wxCommandEvent& event)
{

	if (!gamePanel)
	{

		return;

	}

	wxTextEntryDialog dlg(this, "Enter game speed in milliseconds (lower = faster):", "Game Speed", "120");

	if (dlg.ShowModal() == wxID_OK)
	{

		long value;
		if (dlg.GetValue().ToLong(&value) && value > 0)
		{

			gamePanel->SetGameSpeed((int)value);

		}

	}

}

void SnakeFrame::OnChooseBoardSize(wxCommandEvent& event)
{

	if (!gamePanel)
	{

		return;

	}

	wxTextEntryDialog dlg(this, "Enter board size (rows cols):", "Board Size","20 20");

	if (dlg.ShowModal() == wxID_OK)
	{

		long r, c;
		wxString value = dlg.GetValue();

		if (value.BeforeFirst(' ').ToLong(&r) && value.AfterFirst(' ').ToLong(&c) && r > 5 && c > 5)
		{

			gamePanel->SetBoardSize((int)r, (int)c);

		}
	}

}

void SnakeFrame::OnHighScores(wxCommandEvent& event)
{

	HighScoreDialog dlg(this, gamePanel->GetHighScores());

	dlg.ShowModal();

}
