#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>

#include <drogon/drogon.h>

#include <Engine/Manager/Action/ActionManager.h>
#include <Engine/Manager/Creature/CreatureManager.h>
#include <Engine/Manager/Item/ItemManager.h>
#include <Engine/Manager/Server/ServerConfigurationManager.h>
#include <Engine/Manager/Skill/SkillManager.h>
#include <Engine/Manager/Spell/SpellManager.h>
#include <Engine/Manager/World/WorldManager.h>
#include <Infrastructure/Database/Database.h>
#include <Shared/Commons/Singleton.h>

namespace {
// TODO See how to deploy
constexpr const char* DATABASE_PATH = "../../../database/server_data";

constexpr const char* DEFAULT_WORLD_PATH = "../../../IdleData/";
constexpr const char* WORLD_ARGUMENT = "--world";
constexpr const char* WORLD_ENVIRONMENT_VARIABLE = "IDLE_WORLD";

constexpr const char* CONFIGURATION_FOLDER = "Configuration/";
constexpr const char* ITEM_FOLDER = "Item/";
constexpr const char* ACTION_FOLDER = "Action/";
constexpr const char* CREATURE_FOLDER = "Creature/";
constexpr const char* SKILL_FOLDER = "Skill/";
constexpr const char* SPELL_FOLDER = "Spell/";
constexpr const char* WORLD_FOLDER = "World/";

std::string worldPathFromArguments( int argc, char* argv[] ) {
    const std::string argumentWithValue = std::string( WORLD_ARGUMENT ) + "=";

    for ( int index = 1; index < argc; ++index ) {
        const std::string argument = argv[ index ];

        if ( argument == WORLD_ARGUMENT && index + 1 < argc ) {
            return argv[ index + 1 ];
        }

        if ( argument.rfind( argumentWithValue, 0 ) == 0 ) {
            return argument.substr( argumentWithValue.size() );
        }
    }

    return "";
}

std::string resolveWorldPath( int argc, char* argv[] ) {
    std::string worldPath = worldPathFromArguments( argc, argv );

    if ( worldPath.empty() ) {
        const char* environmentValue = std::getenv( WORLD_ENVIRONMENT_VARIABLE );
        worldPath = environmentValue ? environmentValue : "";
    }

    if ( worldPath.empty() ) {
        worldPath = DEFAULT_WORLD_PATH;
    }

    if ( worldPath.back() != '/' && worldPath.back() != '\\' ) {
        worldPath += '/';
    }

    return worldPath;
}
} // namespace

int main( int argc, char* argv[] ) {
    const std::string worldPath = resolveWorldPath( argc, argv );

    if ( !std::filesystem::is_directory( worldPath ) ) {
        std::cerr << "main [WORLD NOT FOUND] '" << worldPath << "' is not a directory. Use --world <folder> or the " << WORLD_ENVIRONMENT_VARIABLE << " variable." << std::endl;
        return 1;
    }

    std::cout << "Starting Server [WORLD] " << worldPath << std::endl;

    // --- Database ---
    Commons::Singleton<Database::Database>::instance().initialize( DATABASE_PATH );

    // --- Server Configuration ---
    Commons::Singleton<Manager::ServerConfigurationManager>::instance().initialize( worldPath + CONFIGURATION_FOLDER );

    // --- Items ---
    Commons::Singleton<Manager::ItemManager>::instance().initialize( worldPath + ITEM_FOLDER );

    // --- Creatures ---
    Commons::Singleton<Manager::CreatureManager>::instance().initialize( worldPath + CREATURE_FOLDER );

    // --- Skills ---
    Commons::Singleton<Manager::SkillManager>::instance().initialize( worldPath + SKILL_FOLDER );

    // --- Spells ---
    Commons::Singleton<Manager::SpellManager>::instance().initialize( worldPath + SPELL_FOLDER );

    // --- Actions ---
    Commons::Singleton<Manager::ActionManager>::instance().initialize( worldPath + ACTION_FOLDER );

    // --- World ---
    Commons::Singleton<Manager::WorldManager>::instance().initialize( worldPath + WORLD_FOLDER );

    drogon::app()
        .addListener( "0.0.0.0", 8080 )
        .setThreadNum( std::thread::hardware_concurrency() )
        .registerPostHandlingAdvice( []( const drogon::HttpRequestPtr& request, const drogon::HttpResponsePtr& response ) {
            response->addHeader( "Access-Control-Allow-Origin", "*" );
            response->addHeader( "Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS" );
            response->addHeader( "Access-Control-Allow-Headers", "Content-Type, Authorization" );
        } )
        .run();

    std::cout << "Ending Server" << std::endl;

    return 0;
}
