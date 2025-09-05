#include "Role.h"
#include <iostream>
using namespace std;

std::map<std::string, int> dir = {{"east", 0}, {"north", 1}, {"up", 2}, {"down", 3}, {"south", 4}, {"west", 5}};
std::string direction[6] = {"east", "north", "up", "down", "south", "west"};

Role::Role() = default;

Role::~Role() = default;

vector<int> Role::position()
{
    return vector<int>{x, y, z};
}

void Role::SetRole(int x, int y, int z)
{
    this->x = x;
    this->y = y;
    this->z = z;
    room_name = to_string(this->z) + to_string(this->y) + to_string(this->x);
}

bool meet(Role r1, Role r2)
{
    return r1.x == r2.x && r1.y == r2.y && r1.z == r2.z;
}

void Role::printposition()
{
    vector<int> pos = this->position();
    cout << "{" << pos[0] << ", " << pos[1] << ", " << pos[2] << "}";
}