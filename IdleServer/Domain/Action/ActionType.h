#ifndef ACTIONTYPE_H
#define ACTIONTYPE_H

namespace Domain {

enum class ActionType {
    IDLE,

    COMBAT,

    TRAIN,

    MINING,

    WOODCUTTING,

    FISHING,

    HERBALISM,

    UNKNOWN,
};

} // namespace Domain

#endif // ACTIONTYPE_H
