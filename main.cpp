#include <iostream>
#include "Castle.h"

using namespace std;

int main()
{
    int ew_num, ns_num, ud_num;
    float rate;
    // print out the opening word
    cout << "Please cin the parameters needed: x, y, z and r." << endl
         << "x, y, z are integers that recommended less than 11 but bigger than -1." << endl
         << "r is a float number which is less than 1 but bigger than 0." << endl
         << "And r is related to the number of channels in the game, the larger the r, the more channels." << endl
         << "Now please cin x, y, z and r." << endl;
    // cin the parameters needed
    cin >> ew_num >> ns_num >> ud_num >> rate;
    Castle castle(ew_num, ns_num, ud_num, rate);    // create the castle
    castle.NewRoom();                               // initialize the rooms
    castle.Setgates();                              // randomly set gates between rooms
    castle.Setroleposition();                       // randomly set roles position, including player, princess,monster
    castle.game();                                  // start the game
    castle.printroles();                            // print the role's information
    castle.printroom();                             // print room information
    return 0;
}