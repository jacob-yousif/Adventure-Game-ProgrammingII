#pragma once
#include <iostream>
#include <string>
using namespace std;

class Items
{
    private:
        bool collected;
        string itemName;
        string itemDescription;
    public:
        Items(string, string);
        Items();
        string getItemName();
        string getItemDesc();
        void collect();
        bool getCollected();
            
};