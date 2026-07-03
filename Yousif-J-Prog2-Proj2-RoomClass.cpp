
#include <iostream>
#include <string>
#include <unordered_map>
#include <chrono>
#include "Yousif-J-Prog2-Proj2-ItemClass.cpp"
using namespace std;

class Room {
    private:
        string name;
        string description;
        unordered_map<string, Room*> neighboringRoom;
        unordered_map<string, Items*> itemMap;
        pair<string, bool> locked;
    public:
        Room(string n, string desc)
        {
            name = n;
            description = desc;
        }
        string getName()
        {
            return name;
            // This will return the name of the room
        }
        string getDesc()
        {
            return description;
            // This will return the description of the room
        }
        Room* addNeighbor(string direction, Room* rooms)
        {
            neighboringRoom[direction] = rooms;
            return rooms;
            // This will add a neighboring room on a rooms hashmap
        }
        Room* roomCheckReturn(string direction)
        {
            return neighboringRoom[direction];
            // This will check if a room is in the direction the user enters
        }
        void setPair(string direction, bool doorLocked)
        {
            locked = make_pair(direction, doorLocked);
            // This will set a door to locked in a specific direction
        }
        bool checkLockedTrue()
        {
            return locked.second;
            // This will return if a door is locked or not
        }
        void setLockedFalse()
        {
            locked.second = false;
            // This will set a doors lock to open
        }
        bool checkRoomTrue(string direction)
        {
            return (neighboringRoom.find(direction) != neighboringRoom.end());
            // This will check if there is a room in the direction the user enters
        }
        void removeItem(string itemName)
        {
            itemMap.erase(itemName);
            // This will delete an item in the item hashmap
        }
        void addItem(string itemName, Items* item)
        {
            itemMap[itemName] = item;
            // This will add an item in the item hashmap
        }

        Items* itemCheckReturn(string itemName)
        {
            if (itemMap.empty())
            {
                return nullptr;
            }

            return itemMap[itemName];
            // This will return the item that the user enters
        }
        bool checkItemTrue(string itemName)
        {
            return (itemMap.find(itemName) != itemMap.end());
            // This will check if the item the user enters exists
        }
        void pickItem(Items* itemPtr, Room* currentRoom)
        {
            auto tempItem = (itemMap.begin());
            if (itemMap.empty())
            {
                itemPtr = nullptr;
            }
            else
            {
                itemPtr = tempItem->second;
                // will set itemPtr to the second value in tempItem
            }


            if (itemPtr != nullptr && (*itemPtr).getCollected() == false)
            {
                cout << "There is a " << (*itemPtr).getItemName() << " on the ground.\n";
                // This will tell the user if there is an obtainable item on the ground
            }
            else
            {
                cout << "There are no items on the ground.\n";
                // This will tell the user if there is nothing to pick up
            }
        }
        void movingRooms(Room* currentRoom, bool& generatorOn, int computerPassword, int computerCode, int exitCode, bool& exitDoorOpen, int userExitCode, chrono::high_resolution_clock::time_point& start)
        {
            if (currentRoom->getName() == "Room 3")
            {
                if (generatorOn == true)
                {
                    cout << "The computer is turned on.\nThe computer is asking for a password.\nPlease enter the password\n";
                    cin >> computerPassword;
                    cin.ignore();
                    cin.clear();
                    // This will get the computers password from the user

                    if (computerPassword == computerCode)
                    {
                        cout << "The computer is displaying a code: " << exitCode << endl;
                        // This will display the exit code to the user if they got the computers password correct
                    }
                    else
                    {
                        cout << "That is the wrong password!\n";
                        // This will tell the user if their password was wrong
                    }
                }
                else
                {
                    cout << "The computer does not turn on.\n";
                    // This will tell the user if they did not turn on the gernerator yet
                }
            }
            else if (currentRoom->getName() == "Room 5")
            {
                start = chrono::high_resolution_clock::now();
                // This will start the spider countdown for room 5
            }
            else if (currentRoom->getName() == "Room 7")
            {

                if (exitDoorOpen == false)
                {
                    cout << "The large metal door is closed.\nThere is a small keypad beside the door.\nIt lights up as you approach it.\nPlease enter the password.\n";
                    cin >> userExitCode;
                    // This will get the exit code from the user

                    if (userExitCode == exitCode)
                    {
                        cout << "The large door opens slowly.\n";
                        exitDoorOpen = true;
                        // If the user gets the code correct, they will be allowed to leave
                    }
                }

                if (exitDoorOpen == true)
                {
                    cout << "The large metal door is wide open.\nYou can feel the freezing wind filling up the room.\nYou glance behind your shoulder and see the murderer sprinting after you at full speed.\nYou run as quickly as you can and escape by a hair.\nCongratulations!";
                    // This will tell the user if they can leave the facility
                    exit(0);
                    // This will end the game
                }
            }
            else if (currentRoom->getName() == "Room 8")
            {
                cout << "There is a code written on the wall: " << computerCode << endl;
                if (generatorOn == false)
                {
                    cout << "It looks like this generator can be turned on.\n";
                    // This will tell the user if they can turn on the generator
                }
                else
                {
                    cout << "The generator is running.\n";
                    // This will tell the user if the generator is running
                }
            }
        }
};