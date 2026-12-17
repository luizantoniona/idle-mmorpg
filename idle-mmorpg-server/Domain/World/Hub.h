#ifndef HUB_H
#define HUB_H

#include <memory>
#include <string>
#include <vector>

#include <Domain/Stage/Stage.h>

namespace Domain {

class Hub {
public:
    Hub();

    std::string id() const;
    void setId( const std::string& id );

    std::string name() const;
    void setName( const std::string& name );

    std::string description() const;
    void setDescription( const std::string& description );

    std::vector<std::unique_ptr<Stage>>& stages();
    const std::vector<std::unique_ptr<Stage>>& stages() const;

    void addStage( std::unique_ptr<Stage> stage );

    Stage* stageByLevel( int stageLevel );
    bool hasStageByLevel( int stageLevel ) const;

private:
    std::vector<std::unique_ptr<Stage>> _stages;
    std::string _id;
    std::string _name;
    std::string _description;
};

} // namespace Domain

#endif // HUB_H
