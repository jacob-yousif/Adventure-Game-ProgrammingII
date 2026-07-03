/* Written by: Jacob Yousif
Used ChatGPT to generate some ideas on rooms, stackoverflow to find exit() command, and got some coding help from Dr. Snyder.
The purpose of this program is to be an escape room type game where the player must solve puzzles before being killed by the murderer that has trapped them.*/
#include <iostream>
#include <string> 
#include <stdlib.h> // for colored text on windows
#include <ctime> // to set random numbers to the clock
#include <cstdlib> // for random numbers
#include <chrono> // for room 2 clock + buffer between choices
#include <thread> // same as chrono
#include "Yousif-J-Prog2-Proj2-RoomClass.cpp"
#include "Yousif-J-Prog2-Proj2-ItemClass.cpp"
#include "Yousif-J-Prog2-Proj2-PlayerClass.cpp"
using namespace std;
using namespace std::chrono;

void usingItems(Items* itemPtr2, Room* currentRoom, Player* playerInventoryPtr, bool& endless, bool& generatorOn, Items key) {

    cout << itemPtr2->getItemDesc();
    // This line will display the items description and tell the user what it is doing

    if ((itemPtr2->getItemName() == "lighter") && ((*playerInventoryPtr).checkInventoryItemTrue("block of ice") == true))
    {
        (*playerInventoryPtr).addItem("dimensional gateway", &key);
        // These lines will add the gateway to the users inventory and tell them
    }
    else if (currentRoom->getName() == "Room 8")
    {
        if ((itemPtr2->getItemName() == "canister of fuel"))
        {
            generatorOn = true;
            // These lines will turn on the generator and tell the user
        }
    }
    else if (((itemPtr2->getItemName() == "lockpick")) || ((itemPtr2->getItemName() == "dimensional gateway")))
    {
        currentRoom->setLockedFalse();
        // These lines will unlock the cage in room 5 or the door in room 1 and tell the user

        if (currentRoom->getName() == "Room 1")
        {
            endless = false;
            // This will update the map for the user if they unlocked room1
        }
    }
    else
    {
        cout << "You can't use that item here!\n";
        // This will tell the user if they cant use an item in the room they're in
    }
}

void killer(Player* playerInventoryPtr)
{
    int killerChance = ((rand() % 10) + 1);
    int runChance = ((rand() % 10) + 1);
    // These lines will keep the killers chance of spawning and run chance between 1 and 10

    if (killerChance < 2)
    {
        cout << "The murderer has seen you in this room.\nYou have one chance to run.\n";
        // This will tell the user the murderer has caught them!

        if ((*playerInventoryPtr).checkInventoryItemTrue("axe") == true)
        {
            if (runChance < 2)
            {
                cout << "You swing with the axe, but miss.....\nThe murderer chopped you into tiny little pieces.\nYou died\n";
                // This will display to the user that they died
                exit(0);
                // This will end the game since the user has died
            }
            else
            {
                cout << "You swing with the axe and make your mark on the murderer.\nHe survives, but you get to live on one more day.\n";
                // This will display to the user that they have escaped
            }

            (*playerInventoryPtr).removeItemInventory("axe");
            // This will remove the used item from the players inventory
        }
        else if (runChance < 4)
        {
            cout << "You run as fast as you can from the murderer but he still caught you.....\nHe chopped you into tiny little pieces.\nYou died\n";
            // This will display to the user that they have died
            exit(0);
            // This will end the game since the user has died
        }
        else
        {
            cout << "You escaped the murderer.\nYou get to live on one more day.\n";
            // This will display to the user that they escaped
        }

    }
    else
    {
        cout << "You can hear faint footsteps.....\n";
        // This will let the user know that the killer has a chance of spawning
    }
}

void displayMap(bool& endless)
{
    if (endless == true)
    {
        cout << "------------------------------------\n";
        cout << "|  --------   --------   --------  |\n";
        cout << "|  |      |===|      |===|      |  |\n"; 
        cout << "|  --------   --------   ---  ---  |\n";
        cout << "|                           ||     |\n";
        cout << "|             --------   ---  ---  |\n";
        cout << "|             |      |===|      |  |\n"; 
        cout << "|             --------   ---  ---  |\n";
        cout << "|                           ||     |\n";
        cout << "|                        ---  ---  |\n";
        cout << "|                        |      |  |\n"; 
        cout << "|                        --------  |\n";
        cout << "|                                  |\n";
        cout << "------------------------------------\n";
        // These lines will display the map (before unlocking the hidden door) to the user
    }
    else
    {
        cout << "------------------------------------\n";
        cout << "|  --------   --------   --------  |\n";
        cout << "|  |      |===|      |===|      |  |\n"; 
        cout << "|  ---  ---   --------   ---  ---  |\n";
        cout << "|     ||                    ||     |\n";
        cout << "|  ---  ---   --------   ---  ---  |\n";
        cout << "|  |      |   |      |===|      |  |\n"; 
        cout << "|  ---  ---   --------   ---  ---  |\n";
        cout << "|     ||                    ||     |\n";
        cout << "|  ---  ---              ---  ---  |\n";
        cout << "|  |      |              |      |  |\n"; 
        cout << "|  ---  ---              --------  |\n";
        cout << "|     ||                           |\n";
        cout << "------  ----------------------------\n";
        // These lines will display the true map to the user
    }
}

void clearScrn()
{
    if (system ("cls"))
    {
        system ("clear");
    }
    //These lines will clear the screen to begin the next phase of the game (system cls only works on windows, so this if setup allows it to work cross-platform)
}

Room* pickup(Room* currentRoom, Player* playerInventoryPtr, Items* itemPtr)
{
    string itemPickup;

    cout << "What item would you like to pick up?\n";
    cin.ignore();  
    getline(cin, itemPickup);
    // These lines will get the item that the user wants to pick up

    for(char &c : itemPickup)
    {
        c = tolower(c);
        // This loop will make all of the letters in action lowercase, making it easier for the program to recognize
    }

    if ((*currentRoom).checkItemTrue(itemPickup) == true)
    {
        cout << "You reach to the ground and pick up a " << itemPickup << endl;
        itemPtr = (*currentRoom).itemCheckReturn(itemPickup);
        (*currentRoom).removeItem(itemPickup);
        (*itemPtr).collect();
        (*playerInventoryPtr).addItem(itemPickup, itemPtr);
        // These lines will allow the user to pickup an item and put it in their inventory and mark the item as collected
    }
    else if ((*currentRoom).checkItemTrue(itemPickup) == false)
    {
        cout << "You reach to the ground and pick up nothing\n";
        // This line will tell the user if they cannot pick up an item
    }

    return currentRoom;
}

Room* move(Room* currentRoom)
{
    string direction;

    cout << "Which direction would you like to go?\n";
    cin.ignore();
    getline(cin, direction);
    // These lines will get the direction that the user wants to go

    for(char &d : direction)
    {
        d = tolower(d);
        // This loop will make all of the letters in action lowercase, making it easier for the program to recognize
    }

    if ((*currentRoom).checkRoomTrue(direction) == true && (*currentRoom).checkLockedTrue() == false)
    {
        cout << "Entering the room to the " << direction << " of " << (*currentRoom).getName() << endl;
        currentRoom = (*currentRoom).roomCheckReturn(direction);
        cout << "You are now in " << (*currentRoom).getName() << endl;
        // These lines will tell the user what room they are entering and will update current room accordingly
    }
    else if ((*currentRoom).checkLockedTrue() == true)
    {
        cout << "You tried to open a locked door and failed!\n";
        // This line will tell the user if the door is locked
    }
    else if ((*currentRoom).checkRoomTrue(direction) == false)
    {
        cout << "Your face hit a wall, and you now suffer from a broken nose.\n";
        // This line will tell the user if they cannot go in a direction
    }

    return currentRoom;
}

void use(Player* playerInventoryPtr, Room* currentRoom, Items& key, bool& generatorOn, bool& endless)
{
    string itemUse;
    Items* itemPtr2;

    cout << "What item would you like to use?\n";
    cin.ignore();
    getline(cin, itemUse);
    // These lines will ask the user what item they want to use

    itemPtr2 = playerInventoryPtr->itemInventoryCheckReturn(itemUse);

    if ((itemPtr2 != nullptr) && (*playerInventoryPtr).checkInventoryItemTrue(itemUse) == true)
    {
        usingItems(itemPtr2, currentRoom, playerInventoryPtr, endless, generatorOn, key);
        // This will allow the player to use all the unique items

        (*playerInventoryPtr).removeItemInventory(itemUse);
        // This will remove the used item from the players inventory
    }
    else
    {
        cout << "You don't have that item!\n";
        // This will tell the user if they failed to use an item
    }
}

Room* userAction(Room* currentRoom, Player* playerInventoryPtr, Items* itemPtr, bool& endless, Items key, bool &generatorOn)
{
    string action;

    cout << "What action would you like to take?\n";
    cin >> action;
    // These two lines will get the users action

    for(char &c : action)
    {
        c = tolower(c);
        // This loop will make all of the letters in action lowercase, making it easier for the program to recognize
    }

    if (action == "move")
    {
        currentRoom = move(currentRoom);
        // This will allow the user to move around as they please
    }
    else if (action == "inventory")
    {
        (*playerInventoryPtr).displayInventory();
        // This will display the users inventory
    }
    else if (action == "pickup")
    {
        currentRoom = pickup(currentRoom, playerInventoryPtr, itemPtr);
        // This will allow the user to pick up items
    }
    else if (action == "map")
    {
        displayMap(endless);
        // This will display the map to the user
    }
    else if (action == "use")
    {
        use(playerInventoryPtr, currentRoom, key, generatorOn, endless);
        // This will allow the user to use items
    }
    else if (action == "exit")
    {
        exit(0);
    }

    this_thread::sleep_for(chrono::seconds(3));
    // This will give the user 3 seconds to read what has happened to them before allowing them to move again

    clearScrn();
    // This line will seperate the users previous action from their next
    
    return currentRoom;
}   

void displayStart()
{
    #ifdef __APPLE__
            cout << "--------------------------------\n" << "|                              |\n" << "|   Welcome to \033[31mThe Last Exit\033[0m.  |\n" << "|            1. Enter          |\n" << "|            2. Rules          |\n" << "|            3. Quit           |\n" << "|                              |\n" << "--------------------------------\n";
            // This line will display the start menu to the user on mac.
    #else
            cout << "--------------------------------\n" << "|                              |\n" << "|   Welcome to ";
            system("Color 04");
            cout << "The Last Exit";
            system("Color 00");
            cout << ".  |\n" << "|            1. Enter          |\n" << "|            2. Rules          |\n" << "|            3. Quit           |\n" << "|                              |\n" << "--------------------------------\n";
            // These lines will display the start menu to the user on windows.
    #endif
}

int main()
{
    bool win = false, generatorOn = false, endless = true, exitDoorOpen = false;
    string pause;
    auto start = high_resolution_clock::now();
    // These are the variables that will be used

    srand(time(0));
    int computerCode = ((rand() % 9000) + 1000), computerPassword = 0, userChoice = 0, userExitCode = 0;
    this_thread::sleep_for(chrono::seconds(1));
    int exitCode = ((rand() % 9000) + 1000);
    // These lines will randomize the computer password and exit door code and keep them to 4 digits

    Room room1("Room 1", "You are in a room that seems to stretch on endlessly.\nThere are plenty of valuable paintings on the wall.\n");
    Room room2("Room 2", "You are in a room full of spider webs.\nYou can feel the sensation of a spider on your back.\nYou feel like you can't stay in here long.\n");
    Room room3("Room 3", "You are in a small room.\nThere is a computer on a desk.\nYou can tell that someone has been here recently.\n");
    Room room4("Room 4", "You are in a room made out of concrete.\nThere are weapons scattered all over the walls and ground.\n");
    Room room5("Room 5", "You are in a room made out of dark wood.\nThere is dried blood on the floor that seems to have been there for a while.\n");
    Room room6("Room 6", "You are in a room made out of dark wood.\nThere is a neat carpet on the floor.\nThere is a freezer in the corner of the room.\n");
    Room room7("Room 7", "You are in a room made out of concrete.\nThere is a large metal door to one side of the room.\n");
    Room room8("Room 8", "You are in a room made out of concrete.\nThere is a generator on the back wall of the room.\n");
    // These are the room objects for each room

    Items lockpick("lockpick", "You unlocked the cage! Freedom at last!\n");
    Items fuel("canister of fuel", "You put the fuel into the generator\n");
    Items iceBlock("block of ice", "");
    Items lighter("lighter", "You melted the block of ice and uncovered a... dimensional gateway? But what does it do?\n");
    Items key("dimensional gateway", "You found a secret door in the endless hallway!\n");
    Items axe("axe", "");
    // These are the item objects that will be used

    
    Items* itemPtr = &iceBlock;
    Room* currentRoom = &room5;
    // This is the room pointer to determine the users current room and it is set to the starting room

    room8.addNeighbor("north", &room6);
    // adds the neighbors for room 8
    room7.addNeighbor("north", &room4);
    // adds the neighbors for room 7
    room6.addNeighbor("north", &room3);
    room6.addNeighbor("south", &room8);
    room6.addNeighbor("east", &room5);
    // adds the neighbors for room 6
    room5.addNeighbor("west", &room6);
    room5.setPair("west", true);
    // adds the neighbors for room 5 and marks the room as locked
    room4.addNeighbor("north", &room1);
    room4.addNeighbor("south", &room7);
    // adds the neighbors for room 4
    room3.addNeighbor("south", &room6);
    room3.addNeighbor("east", &room2);
    // adds the neighbors for room 3
    room2.addNeighbor("east", &room1);
    room2.addNeighbor("west", &room3);
    // adds the neighbors for room 2
    room1.addNeighbor("south", &room4);
    room1.setPair("south", true);
    room1.addNeighbor("west", &room2);
    // adds the neighbors for room 1 and marks the secret door as locked

    room5.addItem("lockpick", &lockpick);
    room2.addItem("canister of fuel", &fuel);
    room6.addItem("block of ice", &iceBlock);
    room3.addItem("lighter", &lighter);
    room4.addItem("axe", &axe);
    // Adds all of the items that can be picked up to the item hash map

    do
    {
        clearScrn();
        // This will clear the screen to begin the next process

        displayStart();
        cin >> userChoice;
        // These lines will get the users choice to view the rules or start the game

        clearScrn();
        // This will clear the screen to begin the next process

        if (userChoice == 1)
        {
            string username;
            cout << "Please enter your name.\n";
            cin.ignore();
            getline(cin, username);

            Player inventory(username);
            // This is the players inventory

            Player* playerInventoryPtr = &inventory;

            do 
            {
                cout << (*currentRoom).getDesc();
                // Will display the description of the room telling the user what is in the room

                if ((*currentRoom).checkLockedTrue() == true)
                {
                    cout << "You cannot proceed further into this room.\n";
                    // This will tell the user if they are locked inside of a cage or if they cannot proceed
                }
                else 
                {
                    cout << "You can move freely in this room\n";
                    // This lets the user know if they can move into other rooms
                }

                currentRoom->pickItem(itemPtr, currentRoom);
                // This will show the user if there is an item on the ground

                currentRoom->movingRooms(currentRoom, generatorOn, computerPassword, computerCode, exitCode, exitDoorOpen, userExitCode, start);
                // This will show the user if there is any special components to the room they're in

                currentRoom = userAction(currentRoom, playerInventoryPtr, itemPtr, endless, key, generatorOn);
                // This will allow the user to pick an action

                if (currentRoom == &room5)
                {
                    auto stop = high_resolution_clock::now();
                    if (duration_cast<seconds>(start-stop).count() == 20)
                    {
                        cout << "YOU DIED.\nA giant spider ate your insides!\n";
                        cout <<"                                 |" << endl << "                                 |" << endl << "                                 |" << endl << "                                 |" << endl << "                                 |" << endl << "                                 |" << endl << "                                 |" << endl << "                             _ ----- _" << endl << "                        .-~             ~-.        " << endl << "                      /                     \\ " << endl << "           .-- -- -- |                       | -- -- --." << endl << "       .-~ / ~~ ~~ ~~ \\        O   O        / ~~ ~~ ~~ \\ ~-." << endl << "   .-~   /        _ - ~ ~-.             .-~ ~ - _        \\   ~-." << endl << "       /      /~          /  ~ ----- ~  \\          ~\\      \\ " << endl << "     /       /           /               \\           \\       \\ " << endl <<"            /           /                 \\           \\ " << endl << "           /           /                   \\           \\ " << endl <<"          /           |                     |          \\ " << endl << "                      |                     |" << endl <<"                      |                     |" << endl << "                      |                     |" << endl <<"                      |                     |" << endl;
                        return 0;
                        // If the countdown reaches 0, the player will perish
                    }
                } 

                killer(playerInventoryPtr);
                // This will proc the murderer at the end of the turn

            } while (win == false);
            cout << "Congratulations!\nYou've escaped the facility and have dodged certain death!\n";
            return 0;
            // This will tell the user they won and will end the program
        }
        else if (userChoice == 2)
        {
            cout << "--------------------------------------------------------------------\n";
            cout << "|                               Rules                              |\n";
            cout << "| * To win, you must escape the facility.                          |\n";
            cout << "| * If the murderer catches you, you are given a chance to run     |\n";
            cout << "|   If you fail your chance, he will kill you and you lose.        |\n";
            cout << "| * If the murderer finds something out of place, he will kill you |\n";
            cout << "| * You will have to connect certain items or                      |\n";
            cout << "|   use certain items at certain locations to unlock new areas     |\n";
            cout << "|                                                                  |\n";
            cout << "| * Commands: move (north, south, west, east), pickup,             |\n";
            cout << "|   inventory, use, exit, and map                                  |\n";
            cout << "--------------------------------------------------------------------\n";
            // These lines will display the rules to the user
            
            cout << "Type something and click enter to continue..." << endl;
            cin.ignore();
            getline(cin, pause);
            // The program will continue once the user clicks enter

        }
        else if (userChoice == 3)
        {
            cout << "You chose to quit the system! Goodbye!";
            return 0;
            // These lines will quit the program if the user desires
        }
        else 
        {
            cout << "That is not an option!\nPlease try again.";
            // This line will tell the user to re enter their option if they enter an invalid option
        }
    } while (userChoice != 72);
    return 0;
}