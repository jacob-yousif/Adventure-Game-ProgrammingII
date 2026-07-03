#pragma once
#include <iostream>
#include <string>
#include <unordered_map>
#include "Yousif-J-Prog2-Proj2-ItemClass.h"
using namespace std;

class Player
{
    private:
        string username;
        unordered_map<string, Items*> inventory;
    public:
        Player(string);
        Player();
        void displayInventory();
        void removeItemInventory(string);
        void addItem(string, Items*);
        bool checkInventoryItemTrue(string);
        Items* itemInventoryCheckReturn(string);
};