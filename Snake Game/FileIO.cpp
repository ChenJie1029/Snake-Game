#include "FileIO.h"

void SaveHighScore(int MaxScore) {
	std::ofstream file("highscore.txt");

	file << MaxScore;

	file.close();
}

int LoadHighScore() {
	int MaxScore = 0;

	std::ifstream file("highscore.txt");

	if (file.is_open()) {
		file >> MaxScore;
		file.close();
	}

	return MaxScore;
}