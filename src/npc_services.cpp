/*
**  Written by MtgCore
**  Rewritten by Poszer & Talamortis https://github.com/poszer/ & https://github.com/talamortis/
**  AzerothCore +2019 http://www.azerothcore.org/
**  Cleaned and made into a module by Micrah https://github.com/milestorme/
*/

#include "npc_services.h"
#include "Chat.h"
#include "DBCStores.h"
#include "Group.h"
#include "SpellHistory.h"

static void ResetInstances(Player* player)
{
    for (uint8 i = 0; i < MAX_DIFFICULTY; ++i)
    {
        BoundInstancesMap const& m_boundInstances = sInstanceSaveMgr->PlayerGetBoundInstances(player->GetGUID(), Difficulty(i));
        for (BoundInstancesMap::const_iterator itr = m_boundInstances.begin(); itr != m_boundInstances.end();)
        {
            if (itr->first != player->GetMapId())
            {
                sInstanceSaveMgr->PlayerUnbindInstance(player->GetGUID(), itr->first, Difficulty(i), true, player);
                itr = m_boundInstances.begin();
            }
            else
                ++itr;
        }
    }
}

// ResetInstances() keeps the bind of the map a player is on, so a member inside an instance would keep it.
static bool IsAnyMemberInInstance(Group* group)
{
    bool inside = false;
    group->DoForAllMembers([&inside](Player* member)
    {
        MapEntry const* map = sMapStore.LookupEntry(member->GetMapId());
        inside = inside || (map && map->IsDungeon());
    });
    return inside;
}

bool NpcServices::OnGossipHello(Player* player, Creature* creature)
{
    // Restore Health and Mana
    AddGossipItemFor(player, 10, "|TInterface\\icons\\Spell_Nature_Regenerate:40:40:-18|t Restore HP and MP", GOSSIP_SENDER_MAIN, 1);
    // Reset Instances
    AddGossipItemFor(player, 10, "|TInterface\\icons\\Achievement_BG_winAB_underXminutes:40:40:-18|t Reset Instances", GOSSIP_SENDER_MAIN, 2);
    // Reset Instances for the whole group
    if (Group* group = player->GetGroup())
        if (group->IsLeader(player->GetGUID()))
            AddGossipItemFor(player, 10, "|TInterface\\icons\\Achievement_BG_winAB_underXminutes:40:40:-18|t Reset Instances for my Group", GOSSIP_SENDER_MAIN, 11,
                "Reset instances for your whole group? Every online member loses their saved instance progress. Nobody may be inside an instance.", 0, false);
    // Reset Cooldowns
    AddGossipItemFor(player, 10, "|TInterface\\icons\\SPELL_HOLY_BORROWEDTIME:40:40:-18|t Reset Cooldowns", GOSSIP_SENDER_MAIN, 3);
    // Leave Combat
    AddGossipItemFor(player, 10, "|TInterface\\icons\\Achievement_BG_AB_defendflags:40:40:-18|t Reset Combat", GOSSIP_SENDER_MAIN, 4);
    // Remove Sickness
    AddGossipItemFor(player, 10, "|TInterface\\icons\\Spell_Shadow_DeathScream:40:40:-18|t Remove Sickness", GOSSIP_SENDER_MAIN, 5);
    // Repair Items
    AddGossipItemFor(player, 10, "|TInterface\\icons\\INV_Hammer_24:40:40:-18|t Repair Items", GOSSIP_SENDER_MAIN, 6);
    // Reset Talents
    AddGossipItemFor(player, 10, "|TInterface\\icons\\Achievement_WorldEvent_Lunar:40:40:-18|t Reset Talents", GOSSIP_SENDER_MAIN, 7);
    // Open Bank
    AddGossipItemFor(player, 10, "|TInterface/Icons/INV_Misc_Bag_07:40:40:-18|t Bank", GOSSIP_SENDER_MAIN, 8);
    // Open Mailbox
    AddGossipItemFor(player, 10, "|TInterface/Icons/INV_Letter_11:40:40:-18|t Mail", GOSSIP_SENDER_MAIN, 9);
    // Learn Dualspec
    AddGossipItemFor(player, 10, "|TInterface/Icons/achievement_general:40:40:-18|t Learn Dual Talents", GOSSIP_SENDER_MAIN, 10);

    SendGossipMenuFor(player, 1, creature->GetGUID());
    return true;
}

bool NpcServices::OnGossipSelect(Player* player, Creature* /*creature*/, uint32 /*sender*/, uint32 action)
{
    player->PlayerTalkClass->ClearMenus();

    switch (action)
    {
        case 1: // Restore HP and MP
            CloseGossipMenuFor(player);
            if (player->IsInCombat())
            {
                CloseGossipMenuFor(player);
                ChatHandler(player->GetSession()).SendNotification("You are in combat!");
                return false;
            }
            else if (player->getPowerType() == POWER_MANA)
                player->SetPower(POWER_MANA, player->GetMaxPower(POWER_MANA));

            player->SetHealth(player->GetMaxHealth());
            ChatHandler(player->GetSession()).SendNotification("|cffFFFF00NPC SERVICES \n |cffFFFFFFHP & MP succesfully restored!");
            player->CastSpell(player, 31726);
            break;

        case 2: // Reset Instances
            CloseGossipMenuFor(player);
            ResetInstances(player);

           ChatHandler(player->GetSession()).SendNotification("|cffFFFF00NPC SERVICES \n |cffFFFFFFInstances succesfully reseted!");
            player->CastSpell(player, 59908);
            return true;
            break;

        case 11: // Reset Instances for the whole group
        {
            CloseGossipMenuFor(player);
            Group* group = player->GetGroup();
            // The menu may be stale: leadership can pass on while it is open.
            if (!group || !group->IsLeader(player->GetGUID()))
            {
                ChatHandler(player->GetSession()).SendNotification("Only the group leader can do this!");
                return true;
            }

            if (IsAnyMemberInInstance(group))
            {
                ChatHandler(player->GetSession()).SendNotification("Everyone in the group must leave their instance first!");
                return true;
            }

            // Every online member: a member's own permanent bind wins over the leader's.
            group->DoForAllMembers([](Player* member)
            {
                ResetInstances(member);
                ChatHandler(member->GetSession()).SendNotification("|cffFFFF00NPC SERVICES \n |cffFFFFFFInstances succesfully reseted for your group!");
            });

            player->CastSpell(player, 59908);
            return true;
        }

        case 3: // Reset Cooldowns
            CloseGossipMenuFor(player);
            if (player->IsInCombat())
            {
                CloseGossipMenuFor(player);
                ChatHandler(player->GetSession()).SendNotification("You are in combat!");
                return false;
            }

            player->GetSpellHistory()->ResetAllCooldowns();
            ChatHandler(player->GetSession()).SendNotification("|cffFFFF00NPC SERVICES \n |cffFFFFFFCooldowns succesfully reseted!");
            player->CastSpell(player, 31726);
            break;

        case 4: // Leave Combat
            CloseGossipMenuFor(player);
            player->CombatStop();
            ChatHandler(player->GetSession()).SendNotification("|cffFFFF00NPC SERVICES \n |cffFFFFFFCombat succesfully removed!");
            player->CastSpell(player, 31726);
            break;

        case 5: // Remove Sickness
            CloseGossipMenuFor(player);
            if (player->HasAura(15007))
                player->RemoveAura(15007);
            ChatHandler(player->GetSession()).SendNotification("|cffFFFF00NPC SERVICES \n |cffFFFFFFSickness succesfully removed!");
            player->CastSpell(player, 31726);
            break;

        case 6: // Repair Items
            CloseGossipMenuFor(player);
            player->DurabilityRepairAll(false, 0, false);
            ChatHandler(player->GetSession()).SendNotification("|cffFFFF00NPC SERVICES \n |cffFFFFFFItems repaired succesfully!");
            player->CastSpell(player, 31726);
            break;

        case 7: // Reset Talents
            CloseGossipMenuFor(player);
            player->resetTalents(true);
            player->SendTalentsInfoData(false);
            ChatHandler(player->GetSession()).SendNotification("|cffFFFF00NPC SERVICES \n |cffFFFFFFTalents reseted succesfully!");
            player->CastSpell(player, 31726);
            break;

        case 8:	// BANK
            CloseGossipMenuFor(player);
            player->GetSession()->SendShowBank(player->GetGUID());
            break;

        case 9: // MAIL
            CloseGossipMenuFor(player);
            player->GetSession()->SendShowMailBox(player->GetGUID());
            break;

        case 10: // Learn Dual Talent Specialization
            CloseGossipMenuFor(player);
            if (player->IsInCombat())
            {
                CloseGossipMenuFor(player);
                ChatHandler(player->GetSession()).SendNotification("You are in combat!");
                return false;
            }

            player->learnSpell(63644);
            player->CastSpell(player, 31726);
            player->CastSpell(player, 63624);
            player->learnSpell(63645);
            player->UpdateSpecCount(2);
            ChatHandler(player->GetSession()).SendNotification("|cffFFFF00NPC SERVICES \n |cffFFFFFFDual Talents Learned Succesfully!");
            return true;
            break;

    }
    return true;
}
