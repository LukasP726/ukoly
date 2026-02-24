#pragma once

#include <vector>
#include <array>
#include <string>
#include <stdexcept>

//
// Vlastní výjimka – použije se, pokud někdo zavolá
// Get_Min_Chunk_Average nebo Get_Max_Chunk_Average
// předtím, než došlo k výpočtu Cache_Chunk_Averages().
//
class CacheNotReadyException final : public std::logic_error {
public:
	explicit CacheNotReadyException()
		: std::logic_error("Cache not computed yet. Call Cache_Chunk_Averages() first.") {}
};

//
// Hlavní třída CAnalyzer
//
class CAnalyzer final {

public:
	// velikost "balíčku" měření; počet čísel v souboru je vždy násobkem této konstanty
	constexpr static size_t Measurements_Per_Chunk = 10;

protected:
	// konstruktor přebírající načtená čísla
	CAnalyzer(std::vector<double>&& numbers) noexcept;

public:
	// statická tovární metoda - načte čísla ze souboru
	// může vyhodit výjimku std::invalid_argument nebo std::runtime_error
	static CAnalyzer Create(const std::string& fileName);

	// předpočítá a uloží průměrné hodnoty přes každý balíček hodnot
	void Cache_Chunk_Averages();

	// vrátí nejmenší z průměrů balíčků
	double Get_Min_Chunk_Average() const;

	// vrátí největší z průměrů balíčků
	double Get_Max_Chunk_Average() const;

	// vypočte a vrátí průměry přes sloupce (tj. 1. měření, 2. měření, …)
	std::array<double, Measurements_Per_Chunk> Get_Piecewise_Averages() const;

private:
	// všechna načtená čísla (velikost je násobkem Measurements_Per_Chunk)
	const std::vector<double> mNumbers;

	// uložené průměry jednotlivých balíčků (chunks)
	std::vector<double> mChunkAverages;

	// příznak, zda byla cache spočítána
	bool mCacheReady = false;
};
