#include "ActionFactory.h"

#include <iostream>
#include <set>

#include <Domain/Action/ActionHelper.h>
#include <Engine/Manager/Item/ItemManager.h>
#include <Engine/Manager/Server/ServerImageManager.h>
#include <Shared/Commons/Singleton.h>
#include <Shared/Helper/JsonHelper.h>

namespace {
constexpr const char* ART_FOLDER = "art/";
constexpr const char* ART_IMAGE_PREFIX = "action-";
} // namespace

namespace Manager {

std::unordered_map<Domain::ActionType, std::unique_ptr<Domain::Action>> ActionFactory::createActions( const std::string& actionsPath ) {
    std::cout << "ActionFactory::createActions" << std::endl;

    std::unordered_map<Domain::ActionType, std::unique_ptr<Domain::Action>> actions;

    Json::Value actionsJson = Helper::JsonHelper::loadJsonFile( actionsPath + "actions.json" );

    for ( const auto& actionEntry : actionsJson[ "actions" ] ) {
        std::string actionFilePath = actionsPath + actionEntry.asString() + ".json";

        auto action = createAction( actionsPath, actionFilePath );
        if ( action ) {
            actions[ action->type() ] = std::move( action );

        } else {
            std::cerr << "Failed to load action: " << actionFilePath << std::endl;
        }
    }

    std::cout << "ActionFactory::createActions Number of actions loaded: " << actions.size() << std::endl;

    return actions;
}

std::unique_ptr<Domain::Action> ActionFactory::createAction( const std::string& actionsPath, const std::string& actionPath ) {
    std::cout << "ActionFactory::createAction: " << actionPath << std::endl;

    Json::Value actionJson = Helper::JsonHelper::loadJsonFile( actionPath );

    const std::string actionId = actionJson[ "id" ].asString();
    Domain::ActionType type = Domain::ActionHelper::stringToType( actionId );

    if ( type == Domain::ActionType::UNKNOWN ) {
        std::cerr << "Unmapped action: " << actionId << std::endl;
        return nullptr;
    }

    auto action = std::make_unique<Domain::Action>();
    action->setType( type );
    action->setDescription( actionJson[ "description" ].asString() );

    const std::string art = actionJson.get( "art", "" ).asString();

    if ( !art.empty() ) {
        const std::string idImage = ART_IMAGE_PREFIX + art;

        if ( Commons::Singleton<Manager::ServerImageManager>::instance().loadImage( idImage, actionsPath + ART_FOLDER + art ) ) {
            action->setArt( idImage );

        } else {
            std::cerr << "ActionFactory::createAction [ART NOT LOADED] " << art << " in " << actionPath << std::endl;
        }
    }

    if ( actionJson.isMember( "options" ) ) {
        std::cerr << "ActionFactory::createAction [OPTIONS IGNORED] options now live in hub.json: " << actionPath << std::endl;
    }

    return action;
}

std::vector<Domain::Action> ActionFactory::createHubActions( const Json::Value& actionsJson, const std::string& source ) {
    std::vector<Domain::Action> actions;

    for ( const auto& actionJson : actionsJson ) {
        const std::string actionId = actionJson[ "id" ].asString();
        const Domain::ActionType type = Domain::ActionHelper::stringToType( actionId );

        if ( type == Domain::ActionType::UNKNOWN ) {
            std::cerr << "ActionFactory::createHubActions [UNKNOWN ACTION] " << actionId << " in " << source << std::endl;
            continue;
        }

        Domain::Action action;
        action.setType( type );

        std::set<std::string> optionIds;

        for ( const auto& optionJson : actionJson[ "options" ] ) {
            Domain::ActionOption option;

            option.setId( optionJson.get( "id", "" ).asString() );

            if ( option.id().empty() ) {
                std::cerr << "ActionFactory::createHubActions [MISSING OPTION ID] " << actionId << " in " << source << std::endl;
                continue;
            }

            if ( !optionIds.insert( option.id() ).second ) {
                std::cerr << "ActionFactory::createHubActions [DUPLICATE OPTION ID] " << option.id() << " of " << actionId << " in " << source << std::endl;
                continue;
            }

            option.setMinSkillLevel( optionJson[ "minSkillLevel" ].asInt() );
            option.setDuration( optionJson[ "duration" ].asDouble() );
            option.setExperience( optionJson[ "experience" ].asInt() );
            option.setItemId( optionJson[ "item" ].asString() );
            option.setDescription( optionJson[ "description" ].asString() );

            if ( !option.itemId().empty() && !Commons::Singleton<Manager::ItemManager>::instance().itemById( option.itemId() ) ) {
                std::cerr << "ActionFactory::createHubActions [UNKNOWN ITEM] " << option.itemId() << " in " << source << std::endl;
            }

            if ( option.duration() <= 0.0 ) {
                std::cerr << "ActionFactory::createHubActions [INVALID DURATION] " << actionId << " in " << source << std::endl;
            }

            action.addOption( option );
        }

        actions.push_back( action );
    }

    return actions;
}

} // namespace Manager
