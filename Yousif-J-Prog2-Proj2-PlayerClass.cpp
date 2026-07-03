#include <iostream>
#include <string>
#include <unordered_map>
#include "Yousif-J-Prog2-Proj2-ItemClass.cpp"
using namespace std;

class Player
{
    private:
        string username;
        unordered_map<string, Items*> inventory;
    public:
        Player(string user)
        {
            username = user;
        }
        Player()
        {
            username = "";
        }
        void displayInventory()
        {
            cout << "----------------------------\n";
            for (pair<string, Items*> bruh : inventory)
            {
                cout << bruh.first << endl;
                // This will cout all of the items in the users inventory
            }
            cout << "----------------------------\n";
        }
        void removeItemInventory(string itemNameInventory)
        {
            inventory.erase(itemNameInventory);
            // This will delete an item from the users inventory
        }
        void addItem(string itemName, Items* item)
        {
            inventory[itemName] = item;
            // This will add an item to the users inventory
        }
        bool checkInventoryItemTrue(string itemName)
        {
            return (inventory.find(itemName) != inventory.end());
            // This will check to see if the user has an item in their inventory
        }
        Items* itemInventoryCheckReturn(string itemName)
        {
            if (inventory.empty())
            {
                return nullptr;
            }
            return inventory[itemName];
            // This will return the item in the users inventory
        }
};