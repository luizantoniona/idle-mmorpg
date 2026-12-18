#include "CharacterController.h"

#include <iostream>

#include <Domain/Character/Character.h>
#include <Engine/Manager/Item/ItemManager.h>
#include <Engine/Manager/Server/ServerConfigurationManager.h>
#include <Engine/Manager/World/WorldManager.h>
#include <Repository/Character/CharacterRepository.h>
#include <Shared/Commons/Singleton.h>

namespace {

void mergeInto( Json::Value& target, const Json::Value& source ) {
    for ( const auto& key : source.getMemberNames() ) {
        target[ key ] = source[ key ];
    }
}

Json::Value characterToJson( Domain::Character& character ) {
    Json::Value characterJson = character.toJson();

    mergeInto( characterJson, character.progression().toJson() );
    mergeInto( characterJson, character.stage().toJson() );
    mergeInto( characterJson, character.vitals().toJson() );

    return characterJson;
}

void buildStartingKit( Domain::CharacterEquipment& equipment, Domain::CharacterInventory& inventory ) {
    auto& configuration = Commons::Singleton<Manager::ServerConfigurationManager>::instance();
    auto& itemManager = Commons::Singleton<Manager::ItemManager>::instance();

    for ( const std::string& idItem : configuration.newCharacterEquipment() ) {
        const Domain::Item* item = itemManager.itemById( idItem );
        const Domain::ItemCategory* category = item ? item->categoryDefinition() : nullptr;
        Domain::CharacterEquipmentItem* slot = category ? equipment.slotById( category->slot() ) : nullptr;

        if ( !slot ) {
            std::cerr << "CharacterController::create [INVALID STARTING EQUIPMENT] '" << idItem << "' (unknown or not equippable)" << std::endl;
            continue;
        }

        if ( !slot->id().empty() ) {
            std::cerr << "CharacterController::create [STARTING EQUIPMENT SLOT TAKEN] '" << idItem << "' goes to the slot of '" << slot->id() << "'" << std::endl;
            continue;
        }

        slot->setId( idItem );
    }

    for ( const auto& [ idItem, amount ] : configuration.newCharacterItems() ) {
        if ( !itemManager.itemById( idItem ) ) {
            std::cerr << "CharacterController::create [UNKNOWN STARTING ITEM] '" << idItem << "'" << std::endl;
            continue;
        }

        inventory.addItem( idItem, amount );
    }
}

} // namespace

namespace Network {

void CharacterController::create( const drogon::HttpRequestPtr& request, std::function<void( const drogon::HttpResponsePtr& )>&& callback ) const {
    const NetworkSession& session = AuthFilter::session( request );

    Json::Value body = request->getJsonObject() ? *request->getJsonObject() : Json::Value();

    if ( !body.isMember( "name" ) || !body[ "name" ].isString() ) {
        auto response = drogon::HttpResponse::newHttpJsonResponse( Json::Value() );
        response->setStatusCode( drogon::k400BadRequest );
        callback( response );
        return;
    }

    const std::string name = body[ "name" ].asString();

    std::cout << "CharacterController::create [USER] " << session.idUser() << " [NAME] " << name << std::endl;

    const std::string idHub = Commons::Singleton<Manager::WorldManager>::instance().startingHubId();

    if ( idHub.empty() ) {
        auto response = drogon::HttpResponse::newHttpResponse();
        response->setStatusCode( drogon::k500InternalServerError );
        callback( response );
        return;
    }

    Domain::CharacterEquipment equipment;
    Domain::CharacterInventory inventory;
    buildStartingKit( equipment, inventory );

    int idCharacter = Repository::CharacterRepository().createCharacter( session.idUser(), name, idHub, equipment, inventory );

    if ( idCharacter == 0 ) {
        auto response = drogon::HttpResponse::newHttpResponse();
        response->setStatusCode( drogon::k500InternalServerError );
        callback( response );
        return;
    }

    Json::Value responseJson;
    responseJson[ "message" ] = "Character created";
    responseJson[ "idCharacter" ] = idCharacter;

    auto response = drogon::HttpResponse::newHttpJsonResponse( responseJson );
    response->setStatusCode( drogon::k201Created );
    callback( response );
}

void CharacterController::remove( const drogon::HttpRequestPtr& request, std::function<void( const drogon::HttpResponsePtr& )>&& callback ) const {
    const NetworkSession& session = AuthFilter::session( request );

    Json::Value body = request->getJsonObject() ? *request->getJsonObject() : Json::Value();

    if ( !body.isMember( "characterId" ) || !body[ "characterId" ].isInt() ) {
        auto response = drogon::HttpResponse::newHttpJsonResponse( Json::Value() );
        response->setStatusCode( drogon::k400BadRequest );
        callback( response );
        return;
    }

    const int idCharacter = body[ "characterId" ].asInt();

    std::cout << "CharacterController::remove [USER] " << session.idUser() << " [CHARACTER] " << idCharacter << std::endl;

    auto character = Repository::CharacterRepository().findByIdUserAndIdCharacter( session.idUser(), idCharacter );

    if ( !character ) {
        auto response = drogon::HttpResponse::newHttpResponse();
        response->setStatusCode( drogon::k403Forbidden );
        callback( response );
        return;
    }

    if ( !Repository::CharacterRepository().deleteCharacter( idCharacter ) ) {
        auto response = drogon::HttpResponse::newHttpResponse();
        response->setStatusCode( drogon::k500InternalServerError );
        callback( response );
        return;
    }

    Json::Value responseJson;
    responseJson[ "message" ] = "Character removed";

    auto response = drogon::HttpResponse::newHttpJsonResponse( responseJson );
    response->setStatusCode( drogon::k200OK );
    callback( response );
}

void CharacterController::list( const drogon::HttpRequestPtr& request, std::function<void( const drogon::HttpResponsePtr& )>&& callback ) const {
    const NetworkSession& session = AuthFilter::session( request );

    Json::Value charactersJson( Json::arrayValue );

    for ( const auto& character : Repository::CharacterRepository().findAllByIdUser( session.idUser() ) ) {
        charactersJson.append( characterToJson( *character ) );
    }

    Json::Value responseJson;
    responseJson[ "characters" ] = charactersJson;

    auto response = drogon::HttpResponse::newHttpJsonResponse( responseJson );
    response->setStatusCode( drogon::k200OK );
    callback( response );
}

} // namespace Network
