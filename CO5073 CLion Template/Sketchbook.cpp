//Use this file to do any additional testing of your code
//Run the code under the 'Sketchbook' configuration
//This should be most useful when approaching assignment 2
//The code in this file will not be assessed
#include "Prototype.h"
#include "Simulator.h"
#include "Competition.h"
#include <iostream>

bool competitionWins(const std::string& file, char start, int seed, bool competitionMoves)
{
	Competition smart(file);
	Prototype simple(file);
	simple.seed(seed);

	char letter = start;
	bool smartTurn = competitionMoves;
	while (true)
	{
		const std::string city = smartTurn ? smart.getCity(letter) : simple.getCity(letter);
		if (city.empty()) return !smartTurn;
		smart.markUsed(city);
		simple.markUsed(city);
		letter = city.back();
		smartTurn = !smartTurn;
	}
}

int main()
{
	std::cout << "\n\n\tHello, Sketchbook World!\n\n";

	const std::string file = "Cities.txt";

	//testing 1
	Simulator sim;
	const auto first = sim.run(file, 'p',42);
	const auto second = sim.run(file, 'p', 42);
	const auto other = sim.run(file, 'p', 43);
	std::cout << "\tSame seed identical:   " << (first == second) << "\n";
	std::cout << "\tDifferent seed differs:    " << (first != other) << "\n";

	//testing 2
	Simulator a;
	Simulator b;
	std::cout << "\t1000 games took:       " << a.batch(file, 1000, 7) << " seconds\n";
	b.batch(file, 1000, 7);
	std::cout << "\tBatch reproducible:    " << (a.getResults() == b.getResults()) << "\n";
	std::cout << "\tGames stored:          " << a.getResults().size() << "\n";

	//testing 3
	int wins = 0;
	const int games = 1000;
	for (int g = 0; g < games; ++g)
	{
		const char start = static_cast<char>('a' + (g % 26));
		if (competitionWins(file, start, g, g % 2 == 0)) wins++;
	}
	std::cout << "\tCompetition wins:      " << wins << " of" << games << "\n\n";

	return 0;
}