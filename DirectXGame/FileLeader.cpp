#include "FileLeader.h"

void LoadJson::LoadFile(std::string& fileName) {
	std::ifstream ifs(fileName);
	if (!ifs.is_open()) {
		std::cerr << "ファイルが開けませんでした。" << std::endl;
		return;
	}
}
