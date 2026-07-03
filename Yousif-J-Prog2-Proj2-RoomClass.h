#pragma once
#include <iostream>
#include <string>
#include <unordered_map>
#include <chrono>
#include "Yousif-J-Prog2-Proj2-ItemClass.h"
using namespace std;

class Room 
{
    private:
        string name;
        string description;
        unordered_map<string, Room*> neighboringRoom;
        unordered_map<string, Items*> itemMap;
        pair<string, bool> locked;
    public:
        Room(string, string);
        Room();
        string getName();
        string getDesc();
        Room* addNeighbor(string, Room*);
        Room* roomCheckReturn(string);
        void setPair(string, bool);
        bool checkLockedTrue();
        void setLockedFalse();
        bool checkRoomTrue(string);
        void removeItem(string);
        void addItem(string, Items*);
        Items* itemCheckReturn(string);
        bool checkItemTrue(string);
        void pickItem(Items*, Room*);
        void movingRooms(Room*, bool&, int, int, int, bool&, int, chrono::high_resolution_clock::time_point&);
};