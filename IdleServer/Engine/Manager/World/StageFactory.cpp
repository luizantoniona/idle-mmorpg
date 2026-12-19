#include "StageFactory.h"

#include <iostream>

#include <Domain/Currency/CurrencyHelper.h>
#include <Engine/Manager/Creature/CreatureManager.h>
#include <Engine/Manager/Item/ItemManager.h>
#include <Engine/Manager/Server/ServerConfigurationManager.h>
#include <Shared/Commons/Singleton.h>
#include <Shared/Helper/JsonHelper.h>

namespace Manager {

std::unique_ptr<Domain::Stage> StageFactory::createStage( const std::string& stageFile ) {
    std::cout << "StageFactory::createStage Creating Stage: " << stageFile << std::endl;

    Json::Value stageJson = Helper::JsonHelper::loadJsonFile( stageFile );

    auto stage = std::make_unique<Domain::Stage>();
    stage->setLevel( stageJson[ "level" ].asInt() );

    if ( stage->level() <= 0 ) {
        std::cerr << "StageFactory::createStage [INVALID LEVEL] " << stageFile << std::endl;
        return nullptr;
    }

    // --- Creatures ---
    for ( const Json::Value& creatureJson : stageJson[ "creatures" ] ) {
        Domain::StageCreature creature;
        creature.setId( creatureJson[ "id" ].asString() );
        creature.setAmount( creatureJson[ "amount" ].asInt() );
        creature.setCreature( Commons::Singleton<Manager::CreatureManager>::instance().creatureById( creature.id() ) );

        if ( !creature.creature() ) {
            std::cerr << "StageFactory::createStage [UNKNOWN CREATURE] " << creature.id() << " in " << stageFile << std::endl;
            return nullptr;
        }

        stage->addCreature( creature );
    }

    // --- Objectives ---
    for ( const Json::Value& objectiveJson : stageJson[ "objectives" ] ) {
        Domain::StageObjective objective;
        objective.setType( objectiveJson[ "type" ].asString() );
        objective.setTarget( objectiveJson[ "target" ].asString() );
        objective.setTargetName( objective.target() );
        objective.setAmount( objectiveJson[ "amount" ].asInt() );

        if ( objective.type() == "KILL" ) {
            bool targetInStage = false;

            for ( const auto& stageCreature : stage->creatures() ) {
                if ( stageCreature.id() == objective.target() ) {
                    targetInStage = true;
                    objective.setTargetName( stageCreature.creature()->name() );
                    break;
                }
            }

            if ( !targetInStage ) {
                std::cerr << "StageFactory::createStage [OBJECTIVE TARGET NOT IN STAGE] " << objective.target() << " in " << stageFile << std::endl;
            }
        }

        if ( objective.type() == "COLLECT" ) {
            const Domain::Item* collectItem = Commons::Singleton<Manager::ItemManager>::instance().itemById( objective.target() );

            if ( collectItem ) {
                objective.setTargetName( collectItem->name() );
            } else {
                std::cerr << "StageFactory::createStage [UNKNOWN COLLECT ITEM] " << objective.target() << " in " << stageFile << std::endl;
            }
        }

        if ( objective.type() != "KILL" && objective.type() != "COLLECT" ) {
            std::cerr << "StageFactory::createStage [UNKNOWN OBJECTIVE TYPE] " << objective.type() << " in " << stageFile << std::endl;
        }

        stage->addObjective( objective );
    }

    // --- Rewards ---
    for ( const Json::Value& rewardJson : stageJson[ "rewards" ] ) {
        Domain::StageReward reward;
        reward.setType( rewardJson[ "type" ].asString() );
        reward.setId( rewardJson[ "id" ].asString() );
        reward.setAmount( rewardJson[ "amount" ].asInt() );

        if ( reward.type() == "ITEM" ) {
            if ( !Commons::Singleton<Manager::ItemManager>::instance().itemById( reward.id() ) ) {
                std::cerr << "StageFactory::createStage [UNKNOWN REWARD ITEM] " << reward.id() << " in " << stageFile << std::endl;
            }

        } else if ( !Commons::Singleton<Manager::ServerConfigurationManager>::instance().economy().currencyByType( Domain::CurrencyHelper::stringToType( reward.type() ) ) ) {
            std::cerr << "StageFactory::createStage [UNKNOWN REWARD TYPE] " << reward.type() << " in " << stageFile << " (use ITEM or a currency type)" << std::endl;
        }

        stage->addReward( reward );
    }

    return stage;
}

} // namespace Manager
