#include <charconv>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>
#include <system_error>

#include <drogon/drogon.h>

#include <Engine/Manager/Action/ActionManager.h>
#include <Engine/Manager/Appearance/AppearanceManager.h>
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
constexpr const char* DATABASE_PATH = "../../../Database/server_data";
constexpr const char* SCHEMA_PATH = "../../../Database/schema.sql";

constexpr const char* DEFAULT_WORLD_PATH = "../../../IdleData/";
constexpr const char* WORLD_ARGUMENT = "--world";
constexpr const char* WORLD_ENVIRONMENT_VARIABLE = "IDLE_WORLD";

constexpr int DEFAULT_PORT = 8080;
constexpr const char* PORT_ARGUMENT = "--port";
constexpr const char* PORT_ENVIRONMENT_VARIABLE = "IDLE_PORT";

constexpr const char* CONFIGURATION_FOLDER = "Configuration/";
constexpr const char* ITEM_FOLDER = "Item/";
constexpr const char* ACTION_FOLDER = "Action/";
constexpr const char* APPEARANCE_FOLDER = "Appearance/";
constexpr const char* CREATURE_FOLDER = "Creature/";
constexpr const char* SKILL_FOLDER = "Skill/";
constexpr const char* WORLD_FOLDER = "World/";

std::string valueFromArguments( int argc, char* argv[], const char* name ) {
    const std::string argumentWithValue = std::string( name ) + "=";

    for ( int index = 1; index < argc; ++index ) {
        const std::string argument = argv[ index ];

        if ( argument == name && index + 1 < argc ) {
            return argv[ index + 1 ];
        }

        if ( argument.rfind( argumentWithValue, 0 ) == 0 ) {
            return argument.substr( argumentWithValue.size() );
        }
    }

    return "";
}

int resolvePort( int argc, char* argv[] ) {
    std::string value = valueFromArguments( argc, argv, PORT_ARGUMENT );

    if ( value.empty() ) {
        const char* environmentValue = std::getenv( PORT_ENVIRONMENT_VARIABLE );
        value = environmentValue ? environmentValue : "";
    }

    if ( value.empty() ) {
        return DEFAULT_PORT;
    }

    int port = 0;
    const char* first = value.data();
    const char* last = first + value.size();

    const std::from_chars_result result = std::from_chars( first, last, port );

    if ( result.ec != std::errc() || result.ptr != last || port < 1 || port > 65535 ) {
        return 0;
    }

    return port;
}

std::string resolveWorldPath( int argc, char* argv[] ) {
    std::string worldPath = valueFromArguments( argc, argv, WORLD_ARGUMENT );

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

    const int port = resolvePort( argc, argv );

    if ( port == 0 ) {
        std::cerr << "main [INVALID PORT] Use --port <1-65535> or the " << PORT_ENVIRONMENT_VARIABLE << " variable." << std::endl;
        return 1;
    }

    std::cout << "Starting Server [WORLD] " << worldPath << " [PORT] " << port << std::endl;

    // --- Database ---
    if ( !Commons::Singleton<Database::Database>::instance().initialize( DATABASE_PATH, SCHEMA_PATH ) ) {
        std::cerr << "main [DATABASE FAILED] could not open '" << DATABASE_PATH << "' or apply '" << SCHEMA_PATH << "'." << std::endl;
        return 1;
    }

    // --- Server Configuration ---
    Commons::Singleton<Manager::ServerConfigurationManager>::instance().initialize( worldPath + CONFIGURATION_FOLDER );

    // --- Appearance ---
    Commons::Singleton<Manager::AppearanceManager>::instance().initialize( worldPath + APPEARANCE_FOLDER );

    // --- Items ---
    Commons::Singleton<Manager::ItemManager>::instance().initialize( worldPath + ITEM_FOLDER );

    // --- Creatures ---
    Commons::Singleton<Manager::CreatureManager>::instance().initialize( worldPath + CREATURE_FOLDER );

    // --- Skills (gathering and vitals from the skills folder, masteries from the item types) ---
    Commons::Singleton<Manager::SkillManager>::instance().initialize( worldPath + SKILL_FOLDER, Commons::Singleton<Manager::ItemManager>::instance().takeMasteries() );

    // --- Spells (declared by the item types) ---
    Commons::Singleton<Manager::SpellManager>::instance().initialize( Commons::Singleton<Manager::ItemManager>::instance().takeSpells() );
    Commons::Singleton<Manager::SkillManager>::instance().validateTrees( Commons::Singleton<Manager::SpellManager>::instance() );

    // --- Actions ---
    Commons::Singleton<Manager::ActionManager>::instance().initialize( worldPath + ACTION_FOLDER );

    // --- World ---
    Commons::Singleton<Manager::WorldManager>::instance().initialize( worldPath + WORLD_FOLDER );

    drogon::app()
        .addListener( "0.0.0.0", static_cast<std::uint16_t>( port ) )
        .setThreadNum( std::thread::hardware_concurrency() )
        .registerPostHandlingAdvice( []( const drogon::HttpRequestPtr& request, const drogon::HttpResponsePtr& response ) {
            response->addHeader( "Access-Control-Allow-Origin", "*" );
            response->addHeader( "Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS" );
            response->addHeader( "Access-Control-Allow-Headers", "Content-Type, Authorization" );
        } )
        .run();

    std::cout << "Ending Server" << std::endl;

    Commons::Singleton<Manager::WorldManager>::instance().finalize();

    return 0;
}
