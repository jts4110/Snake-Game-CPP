#pragma once
#include <wx/wx.h>
#include "HighScore.h"
#include "HighScoreManager.h"

class HighScoreDialog : public wxDialog
{

public:

    HighScoreDialog(wxWindow* parent, const HighScoreManager& manager); // FIX: Remove 'class' keyword

};
