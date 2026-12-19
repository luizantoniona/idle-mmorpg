#ifndef SKILLNODEREQUIREMENT_H
#define SKILLNODEREQUIREMENT_H

#include <string>

namespace Domain {

class SkillNodeRequirement {
public:
    SkillNodeRequirement();

    std::string node() const;
    void setNode( const std::string& node );

    int rank() const;
    void setRank( int rank );

private:
    std::string _node;
    int _rank;
};

} // namespace Domain

#endif // SKILLNODEREQUIREMENT_H
