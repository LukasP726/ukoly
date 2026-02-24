#include "analyzer.h"

#include <fstream>
#include <stdexcept>
#include <ranges>
#include <algorithm>
#include <numeric>

CAnalyzer::CAnalyzer(std::vector<double>&& numbers) noexcept
	: mNumbers(numbers) {
	// NOTE: v teto metode nic nemente!
}

CAnalyzer CAnalyzer::Create(const std::string& fileName) {
	// NOTE: v teto metode nic nemente!

	std::vector<double> numbers;

	// otevre soubor
	std::ifstream ifs(fileName, std::ios::in | std::ios::binary);

	if (!ifs.is_open()) {
		throw std::invalid_argument{ "Nelze otevrit soubor " + fileName };
	}

	// zjisti velikost a pole cisel zvetsi, aby se tam cisla vesla
	ifs.seekg(0, std::ios::end);
	numbers.resize(ifs.tellg() / sizeof(double));
	ifs.seekg(0, std::ios::beg);

	// precte obsah souboru
	ifs.read(reinterpret_cast<char*>(numbers.data()), numbers.size() * sizeof(double));

	// overi, ze se precetlo vsechno
	if (ifs.gcount() != numbers.size() * sizeof(double)) {
		throw std::runtime_error{ "Nelze precist cisla ze souboru " + fileName };
	}

	return CAnalyzer(std::move(numbers));
}

void CAnalyzer::Cache_Chunk_Averages() {
	using namespace std::ranges;
	mChunkAverages.clear();

	if (mNumbers.empty()) {
		mCacheReady = true;
		return;
	}

	// rozděli data na bloky po 10 pomocí views::chunk
	for (auto chunk : mNumbers | views::chunk(Measurements_Per_Chunk)) {
		// spočítá průměr chunku
		double avg = std::accumulate(chunk.begin(), chunk.end(), 0.0) / static_cast<double>(Measurements_Per_Chunk);
		mChunkAverages.push_back(avg);
	}

	mCacheReady = true;
}

double CAnalyzer::Get_Min_Chunk_Average() const {
	if (!mCacheReady || mChunkAverages.empty())
		throw std::logic_error("Cache not computed yet. Call Cache_Chunk_Averages() first.");


	return *std::ranges::min_element(mChunkAverages);
}

double CAnalyzer::Get_Max_Chunk_Average() const {
	if (!mCacheReady || mChunkAverages.empty())
		throw std::logic_error("Cache not computed yet. Call Cache_Chunk_Averages() first.");


	return *std::ranges::max_element(mChunkAverages);
}

std::array<double, CAnalyzer::Measurements_Per_Chunk> CAnalyzer::Get_Piecewise_Averages() const {
	std::array<double, Measurements_Per_Chunk> result{};
	result.fill(0.0);

	if (mNumbers.empty())
		return result;

	size_t chunkCount = mNumbers.size() / Measurements_Per_Chunk;

	// výpočet průměru pro každý sloupec měření
	for (size_t i = 0; i < Measurements_Per_Chunk; ++i) {
		// pomocí views::stride dostaneme každé 10. číslo počínaje i-tým
		auto column = mNumbers
			| std::views::drop(i)
			| std::views::stride(Measurements_Per_Chunk);

		double sum = std::accumulate(column.begin(), column.end(), 0.0);
		result[i] = sum / static_cast<double>(chunkCount);
	}

	return result;
}
