#include "HighScoreManager.h"

#include <fstream>
#include <algorithm>

HighScoreManager::HighScoreManager()
{
    // Ensure the member variable is declared in the header
    Load();
}

void HighScoreManager::Load()
{
    // Use the member variable 'scores' declared in the header
    scores.clear();

    std::ifstream in("highscores.txt");

    if (!in)
    {
        return;
    }

    std::string name;
    int score;

    while (in >> name >> score)
    {
        scores.push_back({ wxString(name), score });
    }
}

void HighScoreManager::Save()
{

	std::ofstream out("highscores.txt");

	if (!out)
	{

		return;

	}

	for (const auto& entry : scores)
	{

		out << entry.name.ToStdString() << " " << entry.score << "\n";

	}

}

bool HighScoreManager::IsHighScore(int score) const
{

	if (scores.size() < MAX_SCORES)
	{

		return true;

	}

	return score > scores.back().score;

}

void HighScoreManager::AddScore(const wxString& name, int score)
{

	scores.push_back({ name, score });

	std::sort(scores.begin(), scores.end(), [](const HighScoreEntry& a, const HighScoreEntry& b)
	{

		return a.score > b.score;

	});

	if (scores.size() > MAX_SCORES)
	{

		scores.resize(MAX_SCORES);

	}

	Save();

}

const std::vector<HighScoreEntry>& HighScoreManager::GetScores() const
{

	return scores;

}
