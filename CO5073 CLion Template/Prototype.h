#pragma once
#define ASSIGNMENT_2

#include <array>
#include <string>
#include <unordered_map>
#include <vector>
#include <random>

/*
	O notation: fill in your time complexities here
		-	Constructor:	O(n)
		-	getCity:		O(1)
		-	checkCity:		O(1) average, O(n) worst case
		-	markUsed		O(1) average, O(n) worst case
		-	restart			O(1)
		-	seed			0(1)
*/

class Prototype
{
public:
	static constexpr size_t letterCount = 26;

	explicit Prototype(const std::string& filename);
	Prototype(const Prototype&) = default;
	Prototype(Prototype&&) = default;
	Prototype& operator=(const Prototype&) = default;
	Prototype& operator=(Prototype&&) = default;
	virtual ~Prototype() = default;

	virtual std::string getCity(char letter) const;
	virtual bool checkCity(const std::string& city) const;
	virtual void markUsed(const std::string& city);
	virtual void restart();
	void seed(int value);

protected:
	size_t unusedOn(size_t shelf) const { return unusedCount.at(shelf); }
	const std::vector<std::string>& citiesOn(size_t shelf) const { return cityLists.at(shelf); }

private:
	std::array<std::vector<std::string>, letterCount> cityLists;
	std::array<size_t, letterCount> unusedCount{};
	std::unordered_map<std::string, size_t> position;
	mutable std::mt19937 generator;
};