#ifndef ACTION_H
#define ACTION_H

#include <vector>

#include "ActionOption.h"
#include "ActionType.h"

namespace Domain {

class Action {
public:
    Action();

    ActionType type() const;
    void setType( ActionType type );

    std::string description() const;
    void setDescription( const std::string& description );

    std::string art() const;
    void setArt( const std::string& art );

    const std::vector<ActionOption>& options() const;
    void addOption( const ActionOption& option );

private:
    ActionType _type;
    std::string _description;
    std::string _art;
    std::vector<ActionOption> _options;
};

} // namespace Domain

#endif // ACTION_H
