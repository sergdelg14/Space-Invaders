//
// Created by Sergio Delgado on 11/19/25.
//

#ifndef SPACEINVADERS_STATEMANAGER_H
#define SPACEINVADERS_STATEMANAGER_H
#include <map>

enum StateType
{MOVING, SHOOT, MISS,
    LAST_STATE
};
class StateManager {
    std::map<StateType, bool> _states;

public:
    StateManager();
    bool getState(StateType state) const;
    void toggleState(StateType state);
    void enableState(StateType state);
    void disableState(StateType state);
    void setState(StateType state, bool status);
};

#endif //SPACEINVADERS_STATEMANAGER_H