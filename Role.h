#ifndef _ROLE_H_
#define _ROLE_H_

#include<string>
#include<map>
#include <vector>

extern std::map<std::string, int> dir;
extern std::string direction[];
class Role
{
protected:
    std::string room_name;
    int x, y, z;
public:
    Role();
    virtual ~Role();
    std::vector<int> position();             // Returns the coordinate function
    void SetRole(int x, int y, int z);       // Set the coordinates of the character
    friend bool meet(Role r1, Role r2);      // The meet function is used to determine whether the characters meet
    void printposition();
};


#endif