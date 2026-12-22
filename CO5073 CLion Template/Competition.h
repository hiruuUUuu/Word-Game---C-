#pragma once
#include "Prototype.h"
#include <limits>

#define Competition_class Competition

class Competition : public Prototype
{
    size_t opponentOptions(char ending, size_t myShelf) const
    {
        if (ending < 'a' || ending > 'z') return 0;
        const auto shelf = static_cast<size_t>(ending - 'a');
        const size_t options = unusedOn(shelf);
        return shelf == myShelf ? options - 1 : options;
    }

public:
    explicit Competition(const std::string& filename) : Prototype(filename) {}

    std::string getCity(char letter) const override
    {
        if (letter < 'a' || letter > 'z') return "";
        const auto shelf = static_cast<size_t>(letter - 'a');
        const size_t available = unusedOn(shelf);
        if (available == 0) return "";

        const std::vector<std::string>& cities = citiesOn(shelf);
        size_t bestIndex = 0;
        size_t bestScore = std::numeric_limits<size_t>::max();
        for (size_t i = 0; i < available; ++i)
        {
            const size_t score = opponentOptions(cities.at(i).back(), shelf);
            if (score < bestScore)
            {
                bestScore = score;
                bestIndex = i;
                if (score == 0) break;
            }
        }
        return cities.at(bestIndex);
    }
};