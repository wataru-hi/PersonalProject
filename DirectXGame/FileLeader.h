#pragma once
#include <nlohmann/json.hpp>
#include <iostream>
#include <fstream>

// 短く書くためのエイリアス
using json = nlohmann::json;

class LoadJson {
public:
	/// <summary>
	/// ファイルを読み込む
	/// </summary>
	/// <param name="fileName"> 読み込むファイル名</param>
	void LoadFile(std::string& fileName);

private:
	json m_data;
}
