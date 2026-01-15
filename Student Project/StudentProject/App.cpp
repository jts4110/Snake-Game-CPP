#include "App.h"
#include "SnakeFrame.h"

wxIMPLEMENT_APP(App);

App::App() {

}

App::~App() {

}

bool App::OnInit() 
{

	// Create the main game window
	SnakeFrame* frame = new SnakeFrame("Snake");

	// Show the window
	frame->Show(true);

	return true;

}