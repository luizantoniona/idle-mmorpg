#include "SkillTree.h"

namespace Domain {

SkillTree::SkillTree() :
    _branches(),
    _nodes() {
}

Json::Value SkillTree::toJson() const {
    Json::Value branchesJson( Json::arrayValue );

    for ( const auto& branch : _branches ) {
        Json::Value branchJson;
        branchJson[ "id" ] = branch.id();
        branchJson[ "name" ] = branch.name();
        branchesJson.append( branchJson );
    }

    Json::Value nodesJson( Json::arrayValue );

    for ( const auto& node : _nodes ) {
        nodesJson.append( node.toJson() );
    }

    Json::Value values;
    values[ "branches" ] = branchesJson;
    values[ "nodes" ] = nodesJson;

    return values;
}

bool SkillTree::empty() const {
    return _nodes.empty();
}

const std::vector<SkillBranch>& SkillTree::branches() const {
    return _branches;
}

void SkillTree::addBranch( const SkillBranch& branch ) {
    _branches.push_back( branch );
}

bool SkillTree::hasBranch( const std::string& id ) const {
    for ( const auto& branch : _branches ) {
        if ( branch.id() == id ) {
            return true;
        }
    }

    return false;
}

const std::vector<SkillNode>& SkillTree::nodes() const {
    return _nodes;
}

void SkillTree::addNode( const SkillNode& node ) {
    _nodes.push_back( node );
}

const SkillNode* SkillTree::nodeById( const std::string& id ) const {
    for ( const auto& node : _nodes ) {
        if ( node.id() == id ) {
            return &node;
        }
    }

    return nullptr;
}

} // namespace Domain
