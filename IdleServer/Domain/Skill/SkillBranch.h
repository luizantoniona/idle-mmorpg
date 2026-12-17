#ifndef SKILLBRANCH_H
#define SKILLBRANCH_H

#include <string>

namespace Domain {

class SkillBranch {
public:
    SkillBranch();

    std::string id() const;
    void setId( const std::string& id );

    std::string name() const;
    void setName( const std::string& name );

private:
    std::string _id;
    std::string _name;
};

} // namespace Domain

#endif // SKILLBRANCH_H
