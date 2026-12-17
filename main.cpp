#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <ctime>
#include <cstdlib>

#include "User.h"
#include "HashTable.h"
#include "Queue.h"
#include "DisjointSet.h"
#include "MaxHeap.h"
#include "SocialNetwork.h"
using namespace std;

int readNumber(string message) {
    string input;
    cout << message;
    cin >> input;
    if (input.length() == 0) return -1;
    int number = 0;
    for (int i = 0; i < (int)input.length(); i++) {
        if (input[i] < '0' || input[i] > '9') return -1;
        number = number * 10 + (input[i] - '0');
    }
    return number;
}

int main() {
    SocialNetwork network(2000);
    if (!network.loadData("data/users.txt", "data/friendships.txt")) {
        cout << "Dataset files were not found. Run the dataset generator first.\n";
        return 0;
    }
    cout << "Social Network loaded. Users: " << network.getUserCount() << "\n";
    int choice;
    do {
        cout << "\n===== SOCIAL NETWORK MENU =====\n";
        cout << "1. Search user by username\n";
        cout << "2. Add friendship\n";
        cout << "3. Remove friendship\n";
        cout << "4. Find degree of separation (BFS)\n";
        cout << "5. Show mutual friends\n";
        cout << "6. Top 5 friend suggestions\n";
        cout << "7. Count and list communities\n";
        cout << "8. Save data\n";
        cout << "9. Add new user\n";
        cout << "0. Save and exit\n";
        choice = readNumber("Enter choice: ");

        if (choice == 1) {
            string username; User found;
            cout << "Username: "; cin >> username;
            if (network.findByUsername(username, found))
                cout << found.id << " | " << found.username << " | " << found.displayName << "\n";
            else cout << "Username not found.\n";
        } else if (choice == 2 || choice == 3) {
            int a = readNumber("First user ID: ");
            int b = readNumber("Second user ID: ");
            if (a < 0 || b < 0) cout << "Invalid numeric input.\n";
            else if (choice == 2)
                cout << (network.addFriend(a, b) ? "Friendship added.\n" : "Could not add friendship. Check IDs or duplicate.\n");
            else
                cout << (network.removeFriend(a, b) ? "Friendship removed.\n" : "Friendship does not exist or ID is invalid.\n");
        } else if (choice == 4) {
            int a = readNumber("Starting user ID: ");
            int b = readNumber("Target user ID: ");
            if (a < 0 || b < 0) cout << "Invalid numeric input.\n";
            else {
                int distance = network.degreeOfSeparation(a, b);
                if (distance == -1) cout << "No connection found, or an ID is invalid.\n";
                else cout << "Degree of separation: " << distance << "\n";
            }
        } else if (choice == 5) {
            int a = readNumber("First user ID: ");
            int b = readNumber("Second user ID: ");
            if (a < 0 || b < 0) cout << "Invalid numeric input.\n";
            else network.showMutualFriends(a, b);
        } else if (choice == 6) {
            int id = readNumber("User ID: ");
            if (id < 0) cout << "Invalid numeric input.\n";
            else network.showTopSuggestions(id);
        } else if (choice == 7) {
            network.showCommunities();
        } else if (choice == 8) {
            cout << (network.saveData("data/users.txt", "data/friendships.txt") ? "Data saved.\n" : "Could not save files.\n");
        } else if (choice == 9) {
            int id = readNumber("New user ID: ");
            string username, displayName;
            cout << "Username (no spaces): "; cin >> username;
            cout << "Display name (no spaces): "; cin >> displayName;
            cout << (id >= 0 && network.addUser(id, username, displayName)
                     ? "User added.\\n" : "Could not add user. Check duplicate ID/username.\\n");
        } else if (choice == 0) {
            network.saveData("data/users.txt", "data/friendships.txt");
            cout << "Data saved. Goodbye.\n";
        } else if (choice != -1) {
            cout << "Invalid menu option.\n";
        } else {
            cout << "Please enter a valid number.\n";
        }
    } while (choice != 0);
    return 0;
}
