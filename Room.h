#ifndef _ROOM_H_
#define _ROOM_H_
#include<string>

class Room
{
private:
    int x, y, z;
public:
    // There are no doors in each direction, there are 1 for 1, and there is 0 for nothing
    int gates[6] = {0, 0, 0, 0, 0, 0};
    int totch = 0;
    std::string type;
    Room();
    ~Room();
    std::string name();
    void settype(int num);
    void Setroom(int x, int y, int z);
};



#endif