#ifndef _CASTLE_H_
#define _CASTLE_H_

#define MAXNUM 10

#include "Room.h"
#include "Role.h"
#include "Player.h"
#include <iostream>
#include <map>
#include <string>
#include <ctime>
#include <random>



class Castle
{
private:
    int ew_num; // x
    int ns_num; // y
    int ud_num; // z
    float rate; // 两个房间连接的可能性，其值小于1
    Room room[MAXNUM][MAXNUM][MAXNUM];
    Role princess, monster, exit;
    Player player;

public:
    Castle(int ew_num, int ns_num, int ud_num, float rate);
    ~Castle();
    void NewRoom();     // initialize room
    void Setgates();    // randomly set gates
    void printroom();   // print the room information
    // to check whether there is a path between two points
    bool ispath(std::vector<int> pos1, std::vector<int> pos2, int inner);
    void resetroomtotch();  // reset
    void Setroleposition();
    void printroles();
    void game();    // the whole game
    void roomstatement();   // when the player enter a room, print relevant information
};
#endif