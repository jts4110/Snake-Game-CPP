#pragma once
#include <vector>
#include <wx/string.h>
#include "HighScore.h"

class HighScoreManager
{
public:

    HighScoreManager();

    void Load();

    void Save();

    bool IsHighScore(int score) const;

    void AddScore(const wxString& name, int score);

    const std::vector<HighScoreEntry>& GetScores() const;

private:
    std::vector<HighScoreEntry> scores;
    const int MAX_SCORES = 10;
};

