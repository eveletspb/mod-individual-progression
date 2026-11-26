#ifndef INDIVIDUAL_PROGRESSION_RAID_ATTUNEMENTS_H
#define INDIVIDUAL_PROGRESSION_RAID_ATTUNEMENTS_H

#include <functional>
#include <initializer_list>
#include <string_view>

class Player;

namespace IndividualProgressionRaidAttunements
{
using Emit = std::function<void(std::initializer_list<std::string_view>)>;

// Executes synchronously from the world-thread chat handler.
bool Execute(Player* requester, std::string_view action, std::string_view code, Emit const& emit);
}

#endif
