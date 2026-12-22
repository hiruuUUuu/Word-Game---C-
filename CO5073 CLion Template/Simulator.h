#pragma once
#include "Prototype.h"
#include <algorithm>
#include <chrono>
#include <limits>
#include <list>
#include <random>
#include <string>
#include <thread>
#include <utility>
#include <vector>

class Simulator
{
    std::vector<std::list<std::string>> results;

    static std::list<std::string> playGame(Prototype& game, char start, int seed)
    {
        game.restart();
        game.seed(seed);

        std::list<std::string> words;
        std::string city = game.getCity(start);
        while (!city.empty())
        {
            game.markUsed(city);
            words.push_back(city);
            city = game.getCity(city.back());
        }
        return words;

    }

public:
    std::list<std::string> run(const std::string& file, char start, int seed) const
    {
        Prototype game(file);
        return playGame(game, start, seed);
    }

    double batch(const std::string& file, int k, int seed)
    {
        const auto startTime = std::chrono::steady_clock::now();
        const size_t count = k > 0 ? static_cast<size_t>(k) : 0;

        std::mt19937 master(static_cast<unsigned int>(seed));
        std::uniform_int_distribution<int> letterPick(0, static_cast<int>(Prototype::letterCount) - 1);
        std::uniform_int_distribution<int> seedPick(0, std::numeric_limits<int>::max());
        std::vector<char> starts(count);
        std::vector<int> seeds(count);
        for (size_t i = 0; i < count; ++i)
        {
            starts.at(i) = static_cast<char>('a' + letterPick(master));
            seeds.at(i) = seedPick(master);
        }

        std::vector<std::list<std::string>> batchResults(count);
        if (count > 0)
        {
            const Prototype base(file);
            const size_t cores = std::max(1U, std::thread::hardware_concurrency());
            const size_t threadCount = std::min(cores, count);
            const size_t chunk = (count + threadCount - 1) / threadCount;

            std::vector<std::thread> workers;
            for (size_t t = 0; t < threadCount; ++t)
            {
                const size_t first = t * chunk;
                const size_t last = std::min(first + chunk, count);
                workers.emplace_back([&, first, last]()
                {
                    Prototype game = base;
                    for (size_t i = first; i < last; ++i)
                        batchResults.at(i) = playGame(game, starts.at(i), seeds.at(i));
                });
            }
            for (std::thread& worker : workers)
                worker.join();
        }

        for (std::list<std::string>& oneGame : batchResults)
            results.push_back(std::move(oneGame));

        const std::chrono::duration<double> elapsed = std::chrono::steady_clock::now() - startTime;
        return elapsed.count();

    }

    std::vector<std::list<std::string>> getResults() const
    {
        return results;
    }
};