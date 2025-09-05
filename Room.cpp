#include "Room.h"
using namespace std;

Room::Room() = default;
Room::~Room() = default;

string ty[6] = {"lobby", "bedroom", "toilet", "bathroom", "kitchen", "dining room"};
string Room::name()
{
    string name = to_string(x) + to_string(y) + to_string(z);
    return name;
}

void Room::Setroom(int x, int y, int z)
{
    this->x = x;
    this->y = y;
    this->z = z;
}

void Room::settype(int num)
{
    if (num)
        type = "lobby";
    else
        type = ty[(x + y + z) % 6];
}
