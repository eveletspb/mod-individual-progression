#include "IndividualProgressionRaidAttunements.h"
#include "IndividualProgression.h"
#include "naxxramas_40.h"

#ifdef MOD_PLAYERBOTS
#include "PlayerbotMgr.h"
#endif

#include <algorithm>
#include <array>
#include <string>
#include <vector>

namespace
{
struct RaidAttunement
{
    std::string_view Code;
    uint32 Item;
    uint32 AlternateItem;
    std::array<uint32, 3> Quests;

    bool HasItem(Player const* member) const
    {
        return !Item || member->HasItemCount(Item, 1, true) ||
            (AlternateItem && member->HasItemCount(AlternateItem, 1, true));
    }

    bool HasQuest(Player const* member) const
    {
        return !Quests.front() || std::any_of(Quests.begin(), Quests.end(),
            [member](uint32 quest) { return quest && member->GetQuestStatus(quest) == QUEST_STATUS_REWARDED; });
    }

    bool Has(Player const* member) const
    {
        return HasItem(member) && HasQuest(member);
    }

    std::string_view Grant(Player* member) const
    {
        uint32 questToMark = 0;
        if (!HasQuest(member))
        {
            for (uint32 quest : Quests)
            {
                if (!quest)
                    continue;
                if (member->GetQuestStatus(quest) != QUEST_STATUS_NONE)
                    return "quest_in_progress";
                Quest const* questTemplate = sObjectMgr->GetQuestTemplate(quest);
                if (!questToMark && questTemplate && !questTemplate->IsRepeatable() && !questTemplate->IsSeasonal())
                    questToMark = quest;
            }
            if (!questToMark)
                return "quest_unavailable";
        }

        if (!HasItem(member) && !member->AddItem(Item, 1))
            return "item_unavailable";

        // Only persist the access marker. RewardQuest would also grant XP, items and reputation.
        if (questToMark)
            member->SetRewardedQuest(questToMark);

        return Has(member) ? "" : "attunement_unconfirmed";
    }
};

constexpr std::array RaidAttunements =
{
    RaidAttunement{ "onyxia40", ITEM_DRAKEFIRE_AMULET, 0, {} },
    RaidAttunement{ "naxx40", 0, 0, { NAXX40_ATTUNEMENT_1, NAXX40_ATTUNEMENT_2, NAXX40_ATTUNEMENT_3 } },
    RaidAttunement{ "serpentshrine", 0, 0, { CUDGEL_OF_KARDESH } },
    RaidAttunement{ "tempestkeep", ITEM_TEMPEST_KEY, 0, { TRIAL_MAGTHERIDON } },
    RaidAttunement{ "hyjal", 0, 0, { VIALS_OF_ETERNITY } },
    RaidAttunement{ "blacktemple", ITEM_MEDALLION_OF_KARABOR, ITEM_BLESSED_MEDALLION_OF_KARABOR, {} },
};

std::string GetRaidAttunementCodes(Player const* member)
{
    std::string codes;
    for (RaidAttunement const& attunement : RaidAttunements)
    {
        if (!attunement.Has(member))
            continue;
        if (!codes.empty())
            codes += ',';
        codes += attunement.Code;
    }

    return codes.empty() ? "-" : codes;
}

bool CanGrantRaidAttunements([[maybe_unused]] Player* member)
{
#ifdef MOD_PLAYERBOTS
    // Selfbots and manually logged-in alts have a normal client session.
    return member->GetSession()->IsHeadless() && sPlayerbotsMgr.GetPlayerbotAI(member);
#else
    return false;
#endif
}
}

bool IndividualProgressionRaidAttunements::Execute(Player* requester, std::string_view action,
    std::string_view code, Emit const& emit)
{
    bool const grant = action == "grant";
    bool const sync = action == "sync";
    if ((!grant && !sync && action != "list") || grant == code.empty())
        return false;

    auto const reject = [&emit, action](std::string_view reason)
    {
        emit({ "BEGIN", action, "0" });
        emit({ "END", action, reason });
        return true;
    };

    if (!requester || !requester->GetSession() || requester->GetSession()->GetSecurity() < SEC_GAMEMASTER)
        return reject("not_allowed");

    Group const* raid = requester->IsInWorld() ? requester->GetGroup() : nullptr;
    if (!raid || !raid->isRaidGroup() || raid->isBGGroup() || raid->isBFGroup())
        return reject("no_raid");
    if ((grant || sync) && !raid->IsLeader(requester->GetGUID()))
        return reject("not_leader");

    std::vector<RaidAttunement const*> requested;
    for (RaidAttunement const& attunement : RaidAttunements)
        if ((grant && attunement.Code == code) || (sync && attunement.Has(requester)))
            requested.push_back(&attunement);

    if (grant && requested.empty())
        return reject("unknown_attunement");

    Group::MemberSlotList const& members = raid->GetMemberSlots();
    emit({ "BEGIN", action, std::to_string(members.size()) });
    bool hadBot = false;
    bool hadFailure = false;
    for (Group::MemberSlot const& slot : members)
    {
        Player* member = ObjectAccessor::FindPlayer(slot.guid);
        if (!member || !member->GetSession() || member->GetSession()->IsLoggingOut())
        {
            emit({ "ROW", slot.name, "-", "offline" });
            hadFailure |= grant || sync;
            continue;
        }

        bool const source = member == requester;
        bool const bot = !source && CanGrantRaidAttunements(member);
        hadBot |= bot;
        std::string_view status = source ? "source" : bot ? "unchanged" : "player_skipped";
        if (bot)
        {
            bool changed = false;
            bool failed = false;
            for (RaidAttunement const* attunement : requested)
            {
                if (attunement->Has(member))
                    continue;
                std::string_view const error = attunement->Grant(member);
                if (error.empty())
                    changed = true;
                else
                {
                    failed = true;
                    emit({ "FAIL", slot.name, attunement->Code, error });
                }
            }
            hadFailure |= failed;
            if (failed)
                status = changed ? "partial" : "failed";
            else if (changed)
                status = "granted";
        }

        emit({ "ROW", slot.name, GetRaidAttunementCodes(member), status });
    }

    std::string_view result = "ok";
    if ((grant || sync) && !hadBot)
        result = "no_bots";
    else if (hadFailure)
        result = "partial";
    emit({ "END", action, result });
    return true;
}
