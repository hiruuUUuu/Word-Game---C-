#include "Prototype.h"
#include <cstddef>
#include <string>
#include <fstream>
#include <utility>
#include <random>
#include <vector>

namespace
{
    bool isLowerLetter(char c)
    {
        return c >= 'a' && c <= 'z';
    }

    size_t shelfOf(char letter)
    {
        return static_cast<size_t>(letter - 'a');
    }
}

Prototype::Prototype(const std::string& filename) : generator(std::random_device{}())
{
    std::ifstream file(filename);
    std::string line;
    while (std::getline(file, line))
    {
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ' || line.back() == '\t'))
            line.pop_back();
        if (line.empty()) continue;
        if (!isLowerLetter(line.front())) continue;
        if (position.contains(line)) continue;

        const size_t shelf = shelfOf(line.front());
        position.emplace(line, cityLists.at(shelf).size());
        cityLists.at(shelf).push_back(line);
        unusedCount.at(shelf)++;
    }
}

void Prototype::seed(int value)


{
    generator.seed(static_cast<std::mt19937::result_type>(value));
}

std::string Prototype::getCity(char letter) const
{
    if (!isLowerLetter(letter)) return "";
    const size_t shelf = shelfOf(letter);
    const size_t available = unusedCount.at(shelf);
    if (available == 0) return "";

    std::uniform_int_distribution<size_t> pick(0, available - 1);
    return cityLists.at(shelf).at(pick(generator));
}

bool Prototype::checkCity(const std::string& city) const
{
    const auto found = position.find(city);
    if (found == position.end()) return false;
    return found->second < unusedCount.at(shelfOf(city.front()));
}

void Prototype::markUsed(const std::string& city)
{
    if (!checkCity(city)) return;

    const size_t shelf = shelfOf(city.front());
    std::vector<std::string>& list = cityLists.at(shelf);
    const size_t pos = position.at(city);
    const size_t last = unusedCount.at(shelf) - 1;

    std::swap(list.at(pos), list.at(last));
    position.at(list.at(pos)) = pos;
    position.at(list.at(last)) = last;
    unusedCount.at(shelf)--;
}

void Prototype::restart()
{
    for (size_t shelf = 0; shelf < letterCount; shelf++)
        unusedCount.at(shelf) = cityLists.at(shelf).size();
}