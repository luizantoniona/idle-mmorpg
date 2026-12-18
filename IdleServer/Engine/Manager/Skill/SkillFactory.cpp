#include "SkillFactory.h"

#include <iostream>

#include <Domain/Skill/SkillHelper.h>
#include <Shared/Helper/JsonHelper.h>

namespace Manager {

std::unordered_map<Domain::SkillType, std::unique_ptr<Domain::Skill>> SkillFactory::createSkills( const std::string& skillsPath ) {
    std::cout << "SkillFactory::createSkills" << std::endl;

    std::unordered_map<Domain::SkillType, std::unique_ptr<Domain::Skill>> skills;

    Json::Value skillsConfig = Helper::JsonHelper::loadJsonFile( skillsPath + "skills.json" );

    for ( const auto& skillEntry : skillsConfig[ "skills" ] ) {
        std::string skillPath = skillsPath + skillEntry.asString() + ".json";

        auto skill = createSkill( Helper::JsonHelper::loadJsonFile( skillPath ), skillPath );
        if ( skill ) {
            skills[ skill->type() ] = std::move( skill );

        } else {
            std::cerr << "Failed to load skill: " << skillPath << std::endl;
        }
    }

    std::cout << "SkillFactory::createSkills Number of skills loaded: " << skills.size() << std::endl;

    return skills;
}

std::unique_ptr<Domain::Skill> SkillFactory::createSkill( const Json::Value& skillJson, const std::string& source ) {
    std::cout << "SkillFactory::createSkill Skill: " << source << std::endl;

    const std::string skillId = skillJson[ "id" ].asString();

    Domain::SkillType skillType = Domain::SkillHelper::stringToType( skillId );

    if ( skillType == Domain::SkillType::UNKNOWN ) {
        std::cerr << "Unmapped skill: '" << skillId << "' in " << source << std::endl;
        return nullptr;
    }

    auto skill = std::make_unique<Domain::Skill>();

    skill->setType( skillType );
    skill->setCategory( skillJson[ "category" ].asString() );
    skill->setName( skillJson[ "name" ].asString() );
    skill->setDescription( skillJson[ "description" ].asString() );

    // --- Experience ---
    const auto& expJson = skillJson[ "experience" ];
    skill->setBaseExperience( expJson[ "base" ].asDouble() );
    skill->setGrowthRate( expJson[ "growth" ].asDouble() );

    // --- Milestone ---
    const auto& milestoneJson = skillJson[ "milestone" ];
    if ( !milestoneJson.isNull() ) {
        Domain::SkillMilestone milestone;
        milestone.setInterval( milestoneJson[ "interval" ].asInt() );
        milestone.setType( Domain::SkillHelper::stringToMilestoneType( milestoneJson[ "type" ].asString() ) );
        milestone.setValue( milestoneJson[ "value" ].asDouble() );

        skill->setMilestone( milestone );
    }

    skill->setTree( createTree( skillJson[ "tree" ], skillId ) );

    return skill;
}

Domain::SkillTree SkillFactory::createTree( const Json::Value& treeJson, const std::string& skillId ) {
    Domain::SkillTree tree;

    for ( const Json::Value& branchJson : treeJson[ "branches" ] ) {
        Domain::SkillBranch branch;
        branch.setId( branchJson[ "id" ].asString() );
        branch.setName( branchJson[ "name" ].asString() );

        if ( branch.id().empty() || tree.hasBranch( branch.id() ) ) {
            std::cerr << "SkillFactory::createTree [INVALID OR DUPLICATED BRANCH] '" << branch.id() << "' in skill " << skillId << std::endl;
            continue;
        }

        tree.addBranch( branch );
    }

    for ( const Json::Value& nodeJson : treeJson[ "nodes" ] ) {
        Domain::SkillNode node;

        if ( createNode( nodeJson, tree, skillId, node ) ) {
            tree.addNode( node );
        }
    }

    return tree;
}

bool SkillFactory::createNode( const Json::Value& nodeJson, const Domain::SkillTree& tree, const std::string& skillId, Domain::SkillNode& node ) {
    node.setId( nodeJson[ "id" ].asString() );
    node.setBranch( nodeJson[ "branch" ].asString() );
    node.setName( nodeJson[ "name" ].asString() );
    node.setDescription( nodeJson[ "description" ].asString() );
    node.setMinSkillLevel( nodeJson.get( "minSkillLevel", 0 ).asInt() );
    node.setMaxRank( nodeJson.get( "maxRank", 1 ).asInt() );
    node.setCost( nodeJson.get( "cost", 1 ).asInt() );

    if ( node.id().empty() || tree.nodeById( node.id() ) ) {
        std::cerr << "SkillFactory::createNode [INVALID OR DUPLICATED NODE] '" << node.id() << "' in skill " << skillId << std::endl;
        return false;
    }

    if ( !tree.hasBranch( node.branch() ) ) {
        std::cerr << "SkillFactory::createNode [UNKNOWN BRANCH] '" << node.branch() << "' in node " << node.id() << " of skill " << skillId << std::endl;
        return false;
    }

    if ( node.minSkillLevel() < 0 || node.maxRank() < 1 || node.cost() < 1 ) {
        std::cerr << "SkillFactory::createNode [INVALID NUMBERS] node " << node.id() << " of skill " << skillId << " (minSkillLevel >= 0, maxRank >= 1, cost >= 1)" << std::endl;
        return false;
    }

    const Json::Value& effectJson = nodeJson[ "effect" ];
    node.setEffectType( Domain::SkillHelper::stringToNodeEffectType( effectJson[ "type" ].asString() ) );

    if ( node.effectType() == Domain::SkillNodeEffectType::UNKNOWN ) {
        std::cerr << "SkillFactory::createNode [UNKNOWN EFFECT] '" << effectJson[ "type" ].asString() << "' in node " << node.id() << " of skill " << skillId << std::endl;
        return false;
    }

    if ( node.effectType() == Domain::SkillNodeEffectType::SPELL ) {
        node.setSpell( effectJson[ "spell" ].asString() );

        if ( node.spell().empty() || node.maxRank() != 1 ) {
            std::cerr << "SkillFactory::createNode [INVALID SPELL NODE] " << node.id() << " of skill " << skillId << " (needs a spell and maxRank 1)" << std::endl;
            return false;
        }

    } else {
        node.setValuePerRank( effectJson[ "perRank" ].asDouble() );

        if ( node.valuePerRank() <= 0.0 ) {
            std::cerr << "SkillFactory::createNode [INVALID BONUS NODE] " << node.id() << " of skill " << skillId << " (needs a positive perRank)" << std::endl;
            return false;
        }
    }

    for ( const Json::Value& requirementJson : nodeJson[ "requires" ] ) {
        Domain::SkillNodeRequirement requirement;
        requirement.setNode( requirementJson[ "node" ].asString() );
        requirement.setRank( requirementJson.get( "rank", 1 ).asInt() );

        const Domain::SkillNode* required = tree.nodeById( requirement.node() );

        if ( !required || requirement.rank() < 1 || requirement.rank() > required->maxRank() ) {
            std::cerr << "SkillFactory::createNode [INVALID REQUIREMENT] '" << requirement.node() << "' in node " << node.id() << " of skill " << skillId << " (must be a node declared earlier, with a rank from 1 to its maxRank)" << std::endl;
            return false;
        }

        node.addRequirement( requirement );
    }

    return true;
}

} // namespace Manager
