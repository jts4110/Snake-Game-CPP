#pragma once
#include "wx/wx.h"
#include "GamePanel.h"
#include "play.xpm"
#include "pause.xpm"
#include "next.xpm"
#include "trash.xpm"

// Toolbar definitions
#define TOOLBAR_PLAY_BUTTON 30001
#define TOOLBAR_PAUSE_BUTTON 30002   
#define TOOLBAR_NEXT_BUTTON 30003   
#define TOOLBAR_TRASH_BUTTON 30004
#define ID_VIEW_GRID 30005
#define ID_VIEW_HUD 30006
#define ID_MENU_SAVE 30007
#define ID_MENU_OPEN 30008
#define ID_MENU_IMPORT 30009
#define ID_MENU_COLORS 30010
#define ID_MENU_SNAKE_COLOR 30011
#define ID_MENU_FOOD_COLOR 30012
#define ID_MENU_BG_COLOR 30013
#define ID_MENU_SPEED 30014
#define ID_MENU_BOARD_SIZE 30015
#define ID_MENU_HIGHSCORES 30016


// Menu IDs
enum
{

	ID_MENU_NEW = 31001,
	ID_MENU_START,
	ID_MENU_PAUSE,
	ID_MENU_NEXT,
	
};

class SnakeFrame : public wxFrame
{

public:

	// Constructor
	SnakeFrame(const wxString& title);

	// Deconstructor
	~SnakeFrame();

private:

	GamePanel* gamePanel;

	// toolbar event handlers
	void OnStart(wxCommandEvent& event);

	void OnPause(wxCommandEvent& event);

	void OnNext(wxCommandEvent& event);

	void OnClear(wxCommandEvent& event);

	// menu event handlers
	void OnToggleGrid(wxCommandEvent& event);

	void OnToggleHUD(wxCommandEvent& event);

	void OnSave(wxCommandEvent& event);

	void OnOpen(wxCommandEvent& event);

	void OnImport(wxCommandEvent& event);

	void OnChooseColors(wxCommandEvent& event);

	void OnSnakeColor(wxCommandEvent& event);

	void OnFoodColor(wxCommandEvent& event);

	void OnBackgroundColor(wxCommandEvent& event);

	void OnClose(wxCloseEvent& event);

	void OnChooseSpeed(wxCommandEvent& event);

	void OnChooseBoardSize(wxCommandEvent& event);

	void OnHighScores(wxCommandEvent& event);

	wxDECLARE_EVENT_TABLE();

};

