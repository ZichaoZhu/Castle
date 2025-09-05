#include "Castle.h"

using namespace std;

Castle::Castle(int ew_num, int ns_num, int ud_num, float rate)
{
    this->ew_num = ew_num;
    this->ns_num = ns_num;
    this->ud_num = ud_num;
    this->rate = rate;
}

Castle::~Castle() = default;

// set each room basic information
void Castle::NewRoom()
{
    for (int x = 0; x < ew_num; x++)
    {
        for (int y = 0; y < ns_num; y++)
        {
            for (int z = 0; z < ud_num; z++)
            {
                room[x][y][z].Setroom(x, y, z);
                room[x][y][z].settype(0);
            }
        }
    }
}

void Castle::Setgates()
{
    float pro_connect;
    srand(time(0));
    for (int x = 0; x < ew_num; x++)
    {
        for (int y = 0; y < ns_num; y++)
        {
            for (int z = 0; z < ud_num; z++)
            {
                // randomly set the gate
                pro_connect = rand() / (float)RAND_MAX;
                if (x != 0 && room[x][y][z].gates[dir["west"]] == 0 && pro_connect < rate)
                {
                    room[x - 1][y][z].gates[dir["east"]] = 1;
                    room[x][y][z].gates[dir["west"]] = 1;
                    // cout<<"1:  "<<pro_connect<<"   "<<rate<<endl;
                }
                pro_connect = rand() / (float)RAND_MAX;
                if (x != ew_num - 1 && room[x][y][z].gates[dir["east"]] == 0 && pro_connect < rate)
                {
                    room[x + 1][y][z].gates[dir["west"]] = 1;
                    room[x][y][z].gates[dir["east"]] = 1;
                    // cout<<"2:  "<<pro_connect<<"   "<<rate<<endl;
                }

                pro_connect = rand() / (float)RAND_MAX;
                if (y != 0 && room[x][y][z].gates[dir["south"]] == 0 && pro_connect < rate)
                {
                    room[x][y - 1][z].gates[dir["north"]] = 1;
                    room[x][y][z].gates[dir["south"]] = 1;
                    // cout<<"3:  "<<pro_connect<<"   "<<rate<<endl;
                }
                pro_connect = rand() / (float)RAND_MAX;
                if (y != ns_num - 1 && room[x][y][z].gates[dir["south"]] == 0 && pro_connect < rate)
                {
                    room[x][y + 1][z].gates[dir["south"]] = 1;
                    room[x][y][z].gates[dir["north"]] = 1;
                    // cout<<"4:  "<<pro_connect<<"   "<<rate<<endl;
                }
                pro_connect = rand() / (float)RAND_MAX;
                if (z != 0 && room[x][y][z].gates[dir["down"]] == 0 && pro_connect < rate)
                {
                    room[x][y][z - 1].gates[dir["up"]] = 1;
                    room[x][y][z].gates[dir["down"]] = 1;
                    // cout<<"5:  "<<pro_connect<<"   "<<rate<<endl;
                }
                pro_connect = rand() / (float)RAND_MAX;
                if (z != ud_num - 1 && room[x][y][z].gates[dir["up"]] == 0 && pro_connect < rate)
                {
                    room[x][y][z + 1].gates[dir["down"]] = 1;
                    room[x][y][z].gates[dir["up"]] = 1;
                    // cout<<"6:  "<<pro_connect<<"   "<<rate<<endl;
                }
            }
        }
    }
}

void Castle::printroom()
{
    int edge_num = 0;
    for (int x = 0; x < ew_num; x++)
    {
        for (int y = 0; y < ns_num; y++)
        {
            for (int z = 0; z < ud_num; z++)
            {
                cout <<room[x][y][z].type<<"_"<< room[x][y][z].name() << " : {";
                for (int i = 0; i < 6; i++)
                {
                    cout << direction[i] << ":" << room[x][y][z].gates[i] << "  ";
                    edge_num += room[x][y][z].gates[i];
                }
                cout << "}" << endl;
            }
        }
    }
    edge_num = edge_num / 2;
    cout << "gate_num : " << edge_num << endl;
}

// we use the method DFS to ensure the existence of the path
bool Castle::ispath(vector<int> pos1, vector<int> pos2, int inner)
{
    int x = pos1[0], y = pos1[1], z = pos1[2];
    if (pos1 == pos2)
        return true;
    if (room[x][y][z].totch)
        return false;

    room[x][y][z].totch = 1; // mark the current room as visited

    vector<int> gate(room[x][y][z].gates, room[x][y][z].gates + 6);
    bool result = false;

    if (gate[0] && inner != 0)
        result |= ispath({x + 1, y, z}, pos2, 5);
    if (!result && gate[1] && inner != 1)
        result |= ispath({x, y + 1, z}, pos2, 4);
    if (!result && gate[2] && inner != 2)
        result |= ispath({x, y, z + 1}, pos2, 3);
    if (!result && gate[3] && inner != 3)
        result |= ispath({x, y, z - 1}, pos2, 2);
    if (!result && gate[4] && inner != 4)
        result |= ispath({x, y - 1, z}, pos2, 1);
    if (!result && gate[5] && inner != 5)
        result |= ispath({x - 1, y, z}, pos2, 0);

    room[x][y][z].totch = 0;

    return result;
}

// we use shuffle() to randomly set the position
void Castle::Setroleposition()
{
    bool flag = false;
    // set the seed
    mt19937 gen(random_device{}());

    // initialize posx, posy, posz
    vector<int> posx, posy, posz;
    for (int i = 0; i < ew_num; i++)
        posx.push_back(i);
    for (int i = 0; i < ns_num; i++)
        posy.push_back(i);
    for (int i = 0; i < ud_num; i++)
        posz.push_back(i);
    
    // player
    int gatenum = 0;
    // randomly set posx, posy, posz
    shuffle(posx.begin(), posx.end(), gen);
    shuffle(posy.begin(), posy.end(), gen);
    shuffle(posz.begin(), posz.end(), gen);
    for (int x = 0; x < ew_num; x++)
    {
        for (int y = 0; y < ns_num; y++)
        {
            for (int z = 0; z < ud_num; z++)
            {
                player.SetRole(posx[x], posy[y], posz[z]);
                for (int i = 0; i < 6; i++)
                    gatenum += room[posx[x]][posy[y]][posz[z]].gates[i];
                // make sure that player not in a room without any gate
                if (gatenum > 0)
                    break;
            }
            if (gatenum > 0)
                break;
        }
        if (gatenum > 0)
            break;
    }

    // princess
    flag = false;
    shuffle(posx.begin(), posx.end(), gen);
    shuffle(posy.begin(), posy.end(), gen);
    shuffle(posz.begin(), posz.end(), gen);
    for (int x = 0; x < ew_num; x++)
    {
        for (int y = 0; y < ns_num; y++)
        {
            for (int z = 0; z < ud_num; z++)
            {
                princess.SetRole(posx[x], posy[y], posz[z]);
                resetroomtotch();
                // make sure there is path between player and princess
                flag = !meet(princess, player) && ispath(player.position(), princess.position(), -1);
                if (flag)
                    break;
            }
            if (flag)
                break;
        }
        if (flag)
            break;
    }

    // exit
    flag = false;
    shuffle(posx.begin(), posx.end(), gen);
    shuffle(posy.begin(), posy.end(), gen);
    shuffle(posz.begin(), posz.end(), gen);
    for (int x = 0; x < ew_num; x++)
    {
        for (int y = 0; y < ns_num; y++)
        {
            for (int z = 0; z < ud_num; z++)
            {
                exit.SetRole(posx[x], posy[y], posz[z]);
                resetroomtotch();
                // make sure there is a path between princess and exit
                flag = !meet(princess, exit) && !meet(player, exit) &&
                       ispath(exit.position(), princess.position(), -1);
                if (flag){
                    room[posx[x]][posy[y]][posz[z]].settype(1);
                    break;
                }
            }
            if (flag)
                break;
        }
        if (flag)
            break;
    }

    // monster
    flag = false;
    shuffle(posx.begin(), posx.end(), gen);
    shuffle(posy.begin(), posy.end(), gen);
    shuffle(posz.begin(), posz.end(), gen);
    for (int x = 0; x < ew_num; x++)
    {
        for (int y = 0; y < ns_num; y++)
        {
            for (int z = 0; z < ud_num; z++)
            {
                monster.SetRole(posx[x], posy[y], posz[z]);
                flag = !meet(monster, player) &&
                       !meet(monster, princess) &&
                       !meet(monster, exit);
                if (flag)
                    break;
            }
            if (flag)
                break;
        }
        if (flag)
            break;
    }
}

// refresh the totch of room
void Castle::resetroomtotch()
{
    for (int x = 0; x < ew_num; x++)
        for (int y = 0; y < ns_num; y++)
            for (int z = 0; z < ud_num; z++)
                room[x][y][z].totch = 0;
}

void Castle::printroles()
{
    cout << "player" << " : ";
    player.printposition();
    cout << endl;

    cout << "princess" << " : ";
    princess.printposition();
    cout << endl;

    cout << "monster" << " : ";
    monster.printposition();
    cout << endl;

    cout << "exit" << " : ";
    exit.printposition();
    cout << endl;
}

void Castle::roomstatement()
{
    vector<int> pos(player.position());
    int x = pos[0], y = pos[1], z = pos[2], gatenum = 0;
    cout << "Welcome to the " <<room[x][y][z].type<<"_"<< room[x][y][z].name() << ". There are ";

    // due with the print out of the gate(direction)
    vector<int> gate(room[x][y][z].gates, room[x][y][z].gates + 6);
    for (int i = 0; i < 6; i++)
        gatenum += gate[i];
    cout << gatenum << " exits: ";
    if (gatenum == 1)
    {
        for (int i = 0; i < 6; i++)
        {
            if (gate[i])
                cout << direction[i] << "." << endl;
        }
    }
    else if (gatenum == 2)
    {
        bool firstflag = true;
        for (int i = 0; i < 6; i++)
        {
            if (firstflag && gate[i])
            {
                cout << direction[i] << " and ";
                firstflag = false;
            }
            else if (!firstflag && gate[i])
                cout << direction[i] << "." << endl;
        }
    }
    else
    {
        int count = 0;
        for (int i = 0; i < 6; i++)
        {
            if (gate[i])
            {
                if (count == gatenum - 2)
                    cout << direction[i] << " and ";
                else if (count == gatenum - 1)
                    cout << direction[i] << "." << endl;
                else
                    cout << direction[i] << ", ";
                count++;
            }
        }
    }
}

void Castle::game()
{
    bool gaming = true, find = false;
    string command, action;
    cout << "Welcome to the game \"Save the princess\"!" << endl
         << "In this game, you will play as a knight who goes to rescue the princess and take her out of the castle." << endl
         << "Watch out for monster in the castle!" << endl
         << "At the end of each game, we'll show you the room composition and the locations of each key room." << endl
         << "If you find the game too difficult, you can type \"quit ()\" to end the game early, note that there is a space between \"quit\" and \"()\"." << endl
         << "Have fun with your game!" << endl;
    while (gaming)
    {
        // find the princess, and next is to find the exit
        if (!find && meet(player, princess))
        {
            cout << "Congratulation! You find the princess!" << endl;
            cout << "Princess: Oh my dear knight, you saved me! Now lets find the exit and run away this Castle!" << endl;
            find = true;
        }

        // meet monster, game over
        if (meet(player, monster))
        {
            cout << "Failed! You meet the monster!" << endl;
            gaming = false;
        }

        // find the exit, win
        else if (find && meet(player, exit))
        {
            cout << "Congratulation! You run away this castle!" << endl;
            gaming = false;
        }
        else
        {
            roomstatement();
            cout << "Enter your command:" << endl;
            bool flag = false;
            while (!flag)
            {
                cin >> command >> action;   // read "go" and direction
                if (command == "quit" && action == "()")
                {
                    gaming = false;
                    cout << "Goodbye, we will show the information of the castle." << endl;
                    break;
                }
                for (int i = 0; i < 6; i++)
                {
                    if (action == direction[i] &&
                        room[player.position()[0]][player.position()[1]][player.position()[2]].gates[i])
                        flag = true;
                }
                if (!(flag && command == "go"))
                {
                    cout << "The command is wrong! Please try again!" << endl;
                    flag = false;
                }
            }
            player.move(action);
        }
    }
}