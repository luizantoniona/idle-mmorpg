#include "CharacterSkillsController.h"

#include <iostream>

#include <Domain/Skill/SkillHelper.h>

namespace Engine {

CharacterSkillsController::CharacterSkillsController( CharacterEventBus& eventBus, CharacterMessageSender& messageSender,
                                                      Domain::Character& character,
                                                      Manager::SkillManager& skillManager ) :
    CharacterController( eventBus, messageSender ),
    _characterSkills( character.skills() ),
    _skillManager( skillManager ) {

    _eventBus.subscribe( CharacterEventType::SKILL_EXPERIENCE_GAINED, [ this ]( const CharacterEvent& event ) {
        onSkillExperienceGained( event );
    } );

    _eventBus.subscribe( CharacterEventType::ITEM_EQUIPPED, [ this ]( const CharacterEvent& event ) {
        onItemEquipped( event );
    } );

    _eventBus.subscribe( CharacterEventType::SKILL_LEVEL_GAINED, [ this ]( const CharacterEvent& ) {
        sendSkillTrees();
    } );
}

void CharacterSkillsController::onEnterWorld() {
    for ( auto& [ type, skill ] : _characterSkills.skills() ) {
        Domain::Skill* resolved = _skillManager.skill( type );

        if ( !resolved ) {
            continue;
        }

        skill.setSkill( resolved );
    }

    _messageSender.sendMessage( MessageSenderType::CHARACTER_SKILLS, _characterSkills.toJson() );
    sendSkillTrees();
}

void CharacterSkillsController::onLeaveWorld() {
}

void CharacterSkillsController::onTick() {
}

void CharacterSkillsController::handleMessage( MessageReceiverType type, const Json::Value& payload ) {
    if ( type == MessageReceiverType::CHARACTER_SKILL_NODE_BUY ) {
        buySkillNode( payload[ "skill" ].asString(), payload[ "node" ].asString() );
    }
}

void CharacterSkillsController::buySkillNode( const std::string& idSkill, const std::string& idNode ) {
    const Domain::SkillType skillType = Domain::SkillHelper::stringToType( idSkill );

    Domain::Skill* skillData = _skillManager.skill( skillType );
    const Domain::SkillNode* node = skillData ? skillData->tree().nodeById( idNode ) : nullptr;
    Domain::CharacterSkill* characterSkill = _characterSkills.skill( skillType );

    if ( !node || !characterSkill ) {
        return;
    }

    characterSkill->setSkill( skillData );

    const int rank = characterSkill->nodeRank( idNode );

    if ( rank >= node->maxRank() || characterSkill->level() < node->minSkillLevel() || characterSkill->availablePoints() < node->cost() ) {
        return;
    }

    for ( const auto& requirement : node->requirements() ) {
        if ( characterSkill->nodeRank( requirement.node() ) < requirement.rank() ) {
            return;
        }
    }

    characterSkill->setNodeRank( idNode, rank + 1 );

    Json::Value payload;
    payload[ "skill" ] = static_cast<int>( skillType );
    payload[ "node" ] = idNode;
    payload[ "rank" ] = rank + 1;

    if ( node->effectType() == Domain::SkillNodeEffectType::SPELL ) {
        payload[ "spell" ] = node->spell();
    }

    _eventBus.publish( CharacterEvent( CharacterEventType::SKILL_NODE_BOUGHT, payload ) );

    sendSkillTrees();
}

void CharacterSkillsController::sendSkillTrees() {
    Json::Value treesJson( Json::arrayValue );

    for ( const auto& [ skillType, skillData ] : _skillManager.skills() ) {
        if ( skillData->tree().empty() ) {
            continue;
        }

        Domain::CharacterSkill* characterSkill = _characterSkills.skill( skillType );

        Json::Value ranksJson( Json::objectValue );

        if ( characterSkill ) {
            for ( const auto& [ idNode, rank ] : characterSkill->nodeRanks() ) {
                ranksJson[ idNode ] = rank;
            }
        }

        Json::Value treeJson;
        treeJson[ "skill" ] = Domain::SkillHelper::typeToString( skillType );
        treeJson[ "level" ] = characterSkill ? characterSkill->level() : 0;
        treeJson[ "points" ] = characterSkill ? characterSkill->availablePoints() : 0;
        treeJson[ "ranks" ] = ranksJson;
        treeJson[ "tree" ] = skillData->tree().toJson();

        treesJson.append( treeJson );
    }

    Json::Value payload;
    payload[ "trees" ] = treesJson;
    _messageSender.sendMessage( MessageSenderType::CHARACTER_SKILL_TREES, payload );
}

void CharacterSkillsController::onSkillExperienceGained( const CharacterEvent& event ) {
    const Json::Value& payload = event.payload();
    if ( !payload.isMember( "skill" ) || !payload.isMember( "experience" ) ) {
        return;
    }

    int xpGained = payload[ "experience" ].asInt();

    if ( xpGained <= 0 ) {
        return;
    }

    Domain::SkillType skillType = static_cast<Domain::SkillType>( payload[ "skill" ].asInt() );

    Domain::CharacterSkill* characterSkill = _characterSkills.skill( skillType );

    if ( !characterSkill ) {

        Domain::Skill* skillData = _skillManager.skill( skillType );

        if ( !skillData ) {
            std::cerr << "[CharacterSkillsController] Unknown skill" << std::endl;
            return;
        }

        Domain::CharacterSkill newSkill;
        newSkill.setType( skillType );
        newSkill.setLevel( 0 );
        newSkill.setExperience( 0 );
        newSkill.setSkill( skillData );

        _characterSkills.addSkill( newSkill );

        characterSkill = _characterSkills.skill( skillType );
    }

    if ( !characterSkill ) {
        return;
    }

    applyExperience( characterSkill, xpGained );

    _messageSender.sendMessage( MessageSenderType::CHARACTER_SKILLS, _characterSkills.toJson() );
}

void CharacterSkillsController::onItemEquipped( const CharacterEvent& event ) {
    // TODO: Apply item bonus on skills in the future
}

void CharacterSkillsController::applyExperience( Domain::CharacterSkill* characterSkill, int xpGained ) {
    int newXp = characterSkill->experience() + xpGained;

    int xpNeeded = characterSkill->skill()->experienceForNextLevel( characterSkill->level() );

    while ( newXp >= xpNeeded ) {

        newXp -= xpNeeded;
        characterSkill->setLevel( characterSkill->level() + 1 );

        applyMilestone( characterSkill );

        xpNeeded = characterSkill->skill()->experienceForNextLevel( characterSkill->level() );

        Json::Value payload;
        payload[ "skill" ] = static_cast<int>( characterSkill->type() );
        _eventBus.publish( CharacterEvent( CharacterEventType::SKILL_LEVEL_GAINED, payload ) );
    }

    characterSkill->setExperience( newXp );
}

void CharacterSkillsController::applyMilestone( Domain::CharacterSkill* characterSkill ) {
    const Domain::Skill* skillData = characterSkill->skill();

    if ( !skillData ) {
        return;
    }

    const auto& milestone = skillData->milestone();

    if ( milestone.interval() <= 0 ) {
        return;
    }

    if ( characterSkill->level() % milestone.interval() != 0 ) {
        return;
    }

    double value = milestone.value();

    CharacterEventType eventType;

    switch ( milestone.type() ) {

    case Domain::SkillMilestoneType::VITAL_HEALTH:
        eventType = CharacterEventType::VITAL_MAX_HEALTH_GAINED;
        break;

    case Domain::SkillMilestoneType::VITAL_MANA:
        eventType = CharacterEventType::VITAL_MAX_MANA_GAINED;
        break;

    case Domain::SkillMilestoneType::VITAL_STAMINA:
        eventType = CharacterEventType::VITAL_MAX_STAMINA_GAINED;
        break;

    default:
        std::cerr << "CharacterSkillsController Unknown milestone type" << std::endl;
        return;
    }

    Json::Value payload;
    payload[ "value" ] = value;
    _eventBus.publish( CharacterEvent( eventType, payload ) );
}

} // namespace Engine
