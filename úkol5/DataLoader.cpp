#include "DataLoader.h"

bool Data_Loader::Load(const std::string& file)
{
	std::ifstream fin(file);
	if (!fin.is_open()) {
		std::cerr << "Nelze otevrit soubor: " << file << std::endl;
		return false;
	}

	mLines.clear(); // vycisti stará data

	std::string line;
	bool firstLine = true;

	while (std::getline(fin, line)) {
		if (line.empty())
			continue;

		// přeskočit první řádek s legendou
		if (firstLine) {
			firstLine = false;
			if (line.find("x1") != std::string::npos)
				continue;
		}

		// rozdělit podle čárek
		size_t pos = 0;
		std::string token;
		std::string parts[5];
		int idx = 0;

		while ((pos = line.find(',')) != std::string::npos && idx < 5) {
			parts[idx++] = line.substr(0, pos);
			line.erase(0, pos + 1);
		}
		if (idx < 4) {
			std::cerr << "Chybný formát řádku (málo hodnot): " << line << std::endl;
			continue;
		}
		parts[4] = line; // poslední hodnota = barva

		try {
			Line l;
			l.x1 = std::stoi(parts[0]);
			l.y1 = std::stoi(parts[1]);
			l.x2 = std::stoi(parts[2]);
			l.y2 = std::stoi(parts[3]);
			l.color = parts[4];


			if (l.color != "black" && l.color != "blue" && l.color != "green" &&
				l.color != "yellow" && l.color != "red") {
				std::cerr << "Neplatná barva: " << l.color << std::endl;
				continue;
				}

			mLines.push_back(l);
		}
		catch (const std::exception& e) {
			std::cerr << "Chyba při parsování řádku: " << e.what() << std::endl;
			continue;
		}
	}

	return !mLines.empty();
}

std::list<Data_Loader::Line>::const_iterator Data_Loader::begin() const
{
	return mLines.begin();
}

std::list<Data_Loader::Line>::const_iterator Data_Loader::end() const
{
	return mLines.end();
}
