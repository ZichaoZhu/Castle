#include "Player.h"

using namespace std;

void Player::move(string action)
{
    switch (dir[action])
    {
    case 0:
        x = x + 1;
        break;
    case 5:
        x = x - 1;
        break;
    case 1:
        y = y + 1;
        break;
    case 4:
        y = y - 1;
        break;
    case 2:
        z = z + 1;
        break;
    case 3:
        z = z - 1;
        break;
    }
}