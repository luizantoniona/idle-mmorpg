#ifndef WORLDCOMMAND_H
#define WORLDCOMMAND_H

namespace Engine {

class WorldInstance;

class WorldCommand {
public:
    virtual ~WorldCommand() = default;

    virtual void execute( WorldInstance& world ) = 0;
};

} // namespace Engine

#endif // WORLDCOMMAND_H
