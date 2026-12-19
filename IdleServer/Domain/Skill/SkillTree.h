#ifndef SKILLTREE_H
#define SKILLTREE_H

#include <string>
#include <vector>

#include <json/json.h>

#include "SkillBranch.h"
#include "SkillNode.h"

namespace Domain {

class SkillTree {
public:
    SkillTree();

    Json::Value toJson() const;

    bool empty() const;

    const std::vector<SkillBranch>& branches() const;
    void addBranch( const SkillBranch& branch );
    bool hasBranch( const std::string& id ) const;

    const std::vector<SkillNode>& nodes() const;
    void addNode( const SkillNode& node );
    const SkillNode* nodeById( const std::string& id ) const;

private:
    std::vector<SkillBranch> _branches;
    std::vector<SkillNode> _nodes;
};

} // namespace Domain

#endif // SKILLTREE_H
