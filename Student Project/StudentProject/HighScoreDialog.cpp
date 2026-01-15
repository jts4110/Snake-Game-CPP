#include "HighScoreDialog.h"

HighScoreDialog::HighScoreDialog(wxWindow* parent, const HighScoreManager& manager) : wxDialog(parent, wxID_ANY, "High Scores", wxDefaultPosition, wxSize(300, 400))
{

    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);

    wxListBox* list = new wxListBox(this, wxID_ANY);

    const auto& scores = manager.GetScores();

    for (size_t i = 0; i < scores.size(); i++)
    {

        wxString line;

        line.Printf("%2zu. %-10s  %d", i + 1, scores[i].name, scores[i].score);

        list->Append(line);

    }

    mainSizer->Add(list, 1, wxEXPAND | wxALL, 10);

    wxButton* closeBtn = new wxButton(this, wxID_OK, "Close");
    mainSizer->Add(closeBtn, 0, wxALIGN_CENTER | wxBOTTOM, 10);

    SetSizerAndFit(mainSizer);

}
