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
        Items(string itemName2, string itemDesc)
        {
            collected = false;
            itemName = itemName2;
            itemDescription = itemDesc;
        }
        string getItemName()
        {
            return itemName;
            // This will return the items name
        }
        string getItemDesc()
        {
            return itemDescription;
            // This will return the items description
        }
        void collect()
        {
            collected = true;
            // This will set collected to true when the user picks the item up
        }
        bool getCollected()
        {
            return collected;
            // This will return collected
        }
};