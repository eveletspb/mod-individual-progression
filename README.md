# Individual Player Progression

## Azerothcore Module

This module simulates progress through expansions and expansion tiers for individual players.

Each tier is designed to simulate the experience of being within that tier and expansion, within the limitations of the WotLK client. This means Vanilla content is like it was during Vanilla WoW.

The goal of the module is to focus on the journey of the player. All catch-up mechanics have been removed. There is no goal to rush to end-game or find a "fresh" server, because each new character is a fresh experience.

Note that this module either requires many players working together, or adjustments for smaller raid size to allow individual groups to progress. This module works well together with Playerbots and NPCbots.

Lower-level content added in later expansions that is not "catch-up" content has NOT been removed. This includes Draenei and Blood Elf starting zones, Inscription and Jewelcrafting skills, new quests and hubs added to the Vanilla world in TBC, and so on. I feel this content does not negatively impact the player journey like "catch-up" content. Some of this content can optionally be phased until the appropriate patch in which it was introduced for those who prefer an even more authentic Vanilla world - see the optional SQL files for more details.

## How this fork differs

This fork adds GM commands for managing raid attunements for Playerbots.

### Naxxramas 40 attunement for one character

Use `.ip attune naxx40 <player>` to grant the selected online character or bot the
Naxxramas 40 attunement. The command is safe to repeat and requires Game Master access.

### Playerbot Manager raid attunements

Use these GM commands in your current in-game raid.

- `.ip attune raid list` reads the attunements of raid members.
- `.ip attune raid grant <attunement>` grants a selected attunement.
- `.ip attune raid sync` adds missing attunements from the character who ran the command.

Grant and sync additionally require raid leadership. Only online Playerbots with
a headless session can receive attunements. This includes altbots and random
bots. Human clients, selfbots and offline members are skipped. A repeated
command skips attunements already held, including items kept in the bank.
The commands add access items and rewarded quest markers. They preserve active
quests and do not run the normal quest reward routine. Raid entry still applies
its usual progression, level and inventory requirements.

Supported codes are `onyxia40`, `naxx40`, `serpentshrine`, `tempestkeep`,
`hyjal` and `blacktemple`. Tempest Keep requires both its key and quest marker.

Each reply is a series of system chat lines in this order:

```text
PBM_ATTUNE_V1 BEGIN <action> <row-count>
PBM_ATTUNE_V1 [FAIL <name> <attunement> <reason>]
PBM_ATTUNE_V1 ROW <name> <comma-separated-codes-or-dash> <member-status>
PBM_ATTUNE_V1 END <action> <result>
```

Each member has one row. An optional failure line for each failed attunement
precedes that member's row. Codes describe the state after the command. A dash
means an empty set for an online character or unknown for an offline character.
Member statuses are `source`, `player_skipped`, `offline`, `unchanged`,
`granted`, `partial` and `failed`. Results are `ok`, `partial`, `no_bots`,
`no_raid`, `not_leader` and `unknown_attunement`. A command rejected by the
raid handler has zero rows. Game Master permission and argument syntax are
also enforced by the command parser.

When statically linked alongside a compatible mod-multibot-bridge, both
transports use the same raid attunement handler. The handler also checks GM
access for requests from the addon protocol.

## Some Included Features
* NPCs and Game Objects are aware of individual player progress, visible depending on player progression
* Restoration of content that was removed, nerfed or released in a later patch. Such as the original Naxxramas, Onyxia and TBC Attunement quests, elite creatures in outdoor areas and riding skills.
* Overhaul of vanilla creatures and quests. (Smart AI, quest drop chances, creature respawn times, patrols and spawn locations have all been restored.)
* Optional power and healing adjustment for Vanilla and TBC content to simulate the original world difficulty.
* WotLK emblems drop based on your progression.
* Original vanilla AV
* Isle of Quel'Danas Progression
* Playerbots support

Here you can find a list of all the [changes](https://github.com/ZhengPeiRu21/mod-individual-progression/wiki/List-of-Changes) and [progression tiers](https://github.com/ZhengPeiRu21/mod-individual-progression/wiki/List-of-Progression-Tiers).

Options are provided that allow changes to the player experience, based on preference. Please see the config file.

## How to Install
Please see [How to Install](https://github.com/ZhengPeiRu21/mod-individual-progression/wiki/How-to-Install)

## Please Note!
This module uses Player Settings to save individual character progress. *Please ensure that EnablePlayerSettings is set to 1 in worldserver.conf or progress will not be saved!* Also, for item changes to take effect, please ensure *DBC.EnforceItemAttributes is set to 0*! This will allow the module to override item stats with their correct Vanilla stats.

### Optional Data Files
Some changes for Vanilla and TBC content require DBC modification. The .mpq file for the client and .dbc files for the server can be found in the "optional" directory. These changes include requiring Vanilla reagents such as Flint and Steel for campfires, changing Level 60 enchanting to use Vanilla and not TBC reagents, profession leveling adjustments, etc. These files are all optional and the module will work without the patch, but these recipes will remain their WotLK versions.

### Optional Recommended Addon
For a more authentic experience, some players may prefer to have pre-3.2 behavior of item prices only being displayed in tooltips when at a vendor. 
This is handled by the client, so I have created an addon that will restore this behavior. The addon can be found here: https://github.com/ZhengPeiRu21/hide-vendor-price

## Discord
[https://discord.gg/PTXxh3KSgQ](https://discord.gg/PTXxh3KSgQ)

## Thank You
Special thanks to the following contributors and projects that made this module possible:
* AzerothCore and TrinityCore, along with ancestors Mangos.
* AzerothCore mod-war-effort
* AzerothCore mod-pvp-titles
* vMangos for Vanilla game and patch progression data
* cMangos for TBC game data
* Sogladev for Naxx 40 scripts and data
