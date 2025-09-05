#ifndef _PLAYER_H_
#define _PLAYER_H_ 

#include "Role.h"
#include <string>

class Player : public Role
{
public:
    void move(std::string action);      // move function
};

#endif