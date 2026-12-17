#include <iostream>
#include <fstream>
#include "SocialNetwork.h"
using namespace std;

SocialNetwork::SocialNetwork(int maxUsers)
    : usernameIndex(4001), bfsQueue(maxUsers), communities(maxUsers), suggestions(maxUsers) {
    capacity = maxUsers;
    userCount = 0;
    users = new User[capacity];
    adjacency = new Edge*[capacity];
    for (int i = 0; i < capacity; i++) adjacency[i] = 0;
}
SocialNetwork::~SocialNetwork() {
    clearEdges();
    delete[] adjacency;
    delete[] users;
}
void SocialNetwork::clearEdges() {
    for (int i = 0; i < capacity; i++) {
        Edge* current = adjacency[i];
        while (current != 0) {
            Edge* next = current->next;
            delete current;
            current = next;
        }
        adjacency[i] = 0;
    }
}
void SocialNetwork::growUsers() {
    int newCapacity = capacity * 2;
    User* newUsers = new User[newCapacity];
    Edge** newAdjacency = new Edge*[newCapacity];
    for (int i = 0; i < newCapacity; i++) newAdjacency[i] = 0;
    for (int i = 0; i < userCount; i++) {
        newUsers[i] = users[i];
        newAdjacency[i] = adjacency[i];
    }
    delete[] users;
    delete[] adjacency;
    users = newUsers;
    adjacency = newAdjacency;
    capacity = newCapacity;
}
int SocialNetwork::findUserIndex(int id) const {
    for (int i = 0; i < userCount; i++)
        if (users[i].id == id) return i;
    return -1;
}
bool SocialNetwork::hasEdge(int a, int b) const {
    int index = findUserIndex(a);
    if (index == -1) return false;
    Edge* current = adjacency[index];
    while (current != 0) {
        if (current->friendId == b) return true;
        current = current->next;
    }
    return false;
}
bool SocialNetwork::addUser(int id, string username, string displayName) {
    if (findUserIndex(id) != -1) return false;
    User existing;
    if (findByUsername(username, existing)) return false;
    if (userCount == capacity) growUsers();
    users[userCount] = User(id, username, displayName);
    adjacency[userCount] = 0;
    if (!usernameIndex.insert(username, id)) return false;
    userCount++;
    return true;
}

bool SocialNetwork::loadData(const char* userFile, const char* friendshipFile) {
    ifstream userInput(userFile);
    ifstream friendInput(friendshipFile);
    if (!userInput || !friendInput) return false;

    clearEdges();
    usernameIndex.clear();
    userCount = 0;
    int id;
    string username, displayName;
    while (userInput >> id >> username >> displayName) {
        addUser(id, username, displayName);
    }
    int a, b;
    while (friendInput >> a >> b) addFriend(a, b);
    return true;
}
bool SocialNetwork::saveData(const char* userFile, const char* friendshipFile) const {
    ofstream userOutput(userFile);
    ofstream friendOutput(friendshipFile);
    if (!userOutput || !friendOutput) return false;
    for (int i = 0; i < userCount; i++)
        userOutput << users[i].id << " " << users[i].username << " " << users[i].displayName << "\n";
    for (int i = 0; i < userCount; i++) {
        Edge* current = adjacency[i];
        while (current != 0) {
            int other = current->friendId;
            int otherIndex = findUserIndex(other);
            if (otherIndex != -1 && i < otherIndex)
                friendOutput << users[i].id << " " << other << "\n";
            current = current->next;
        }
    }
    return true;
}
int SocialNetwork::getUserCount() const { return userCount; }
bool SocialNetwork::findByUsername(string username, User& result) const {
    int id;
    if (!usernameIndex.search(username, id)) return false;
    int index = findUserIndex(id);
    if (index == -1) return false;
    result = users[index];
    return true;
}
bool SocialNetwork::addFriend(int id1, int id2) {
    int a = findUserIndex(id1), b = findUserIndex(id2);
    if (a == -1 || b == -1 || a == b || hasEdge(id1, id2)) return false;
    Edge* first = new Edge;
    first->friendId = id2; first->next = adjacency[a]; adjacency[a] = first;
    Edge* second = new Edge;
    second->friendId = id1; second->next = adjacency[b]; adjacency[b] = second;
    return true;
}
bool SocialNetwork::removeFriend(int id1, int id2) {
    int a = findUserIndex(id1), b = findUserIndex(id2);
    if (a == -1 || b == -1 || !hasEdge(id1, id2)) return false;
    int indexes[2] = {a, b};
    int targets[2] = {id2, id1};
    for (int k = 0; k < 2; k++) {
        Edge* current = adjacency[indexes[k]];
        Edge* previous = 0;
        while (current != 0 && current->friendId != targets[k]) {
            previous = current; current = current->next;
        }
        if (current != 0) {
            if (previous == 0) adjacency[indexes[k]] = current->next;
            else previous->next = current->next;
            delete current;
        }
    }
    return true;
}
int SocialNetwork::degreeOfSeparation(int startId, int targetId) {
    int start = findUserIndex(startId), target = findUserIndex(targetId);
    if (start == -1 || target == -1) return -1;
    if (start == target) return 0;
    int* distance = new int[userCount];
    for (int i = 0; i < userCount; i++) distance[i] = -1;
    bfsQueue.clear();
    distance[start] = 0;
    bfsQueue.enqueue(start);
    int currentIndex;
    while (bfsQueue.dequeue(currentIndex)) {
        Edge* current = adjacency[currentIndex];
        while (current != 0) {
            int next = findUserIndex(current->friendId);
            if (next != -1 && distance[next] == -1) {
                distance[next] = distance[currentIndex] + 1;
                if (next == target) {
                    int answer = distance[next];
                    delete[] distance;
                    return answer;
                }
                bfsQueue.enqueue(next);
            }
            current = current->next;
        }
    }
    int answer = distance[target];
    delete[] distance;
    return answer;
}
void SocialNetwork::showMutualFriends(int id1, int id2) const {
    int a = findUserIndex(id1), b = findUserIndex(id2);
    if (a == -1 || b == -1) { cout << "User not found.\n"; return; }
    int total = 0;
    Edge* current = adjacency[a];
    while (current != 0) {
        int candidate = findUserIndex(current->friendId);
        Edge* check = adjacency[b];
        while (check != 0 && check->friendId != current->friendId) check = check->next;
        if (candidate != -1 && check != 0) {
            cout << users[candidate].username << " (" << users[candidate].displayName << ")\n";
            total++;
        }
        current = current->next;
    }
    if (total == 0) cout << "No mutual friends found.\n";
    else cout << "Total mutual friends: " << total << "\n";
}
void SocialNetwork::showTopSuggestions(int userId) {
    int target = findUserIndex(userId);
    if (target == -1) { cout << "User not found.\n"; return; }
    suggestions.clear();
    for (int candidate = 0; candidate < userCount; candidate++) {
        if (candidate == target || hasEdge(userId, users[candidate].id)) continue;
        int mutual = 0;
        Edge* friendNode = adjacency[target];
        while (friendNode != 0) {
            Edge* check = adjacency[candidate];
            while (check != 0 && check->friendId != friendNode->friendId) check = check->next;
            if (check != 0) mutual++;
            friendNode = friendNode->next;
        }
        if (mutual > 0) suggestions.insert(candidate, mutual);
    }
    int candidate, count, shown = 0;
    cout << "Top friend suggestions:\n";
    while (shown < 5 && suggestions.removeMax(candidate, count)) {
        cout << shown + 1 << ". " << users[candidate].username << " - "
             << users[candidate].displayName << " | Mutual friends: " << count << "\n";
        shown++;
    }
    if (shown == 0) cout << "No suggestions available.\n";
}
void SocialNetwork::showCommunities() {
    communities.reset(userCount);
    for (int i = 0; i < userCount; i++) {
        Edge* current = adjacency[i];
        while (current != 0) {
            int friendIndex = findUserIndex(current->friendId);
            if (friendIndex != -1 && i < friendIndex) communities.unite(i, friendIndex);
            current = current->next;
        }
    }
    int* roots = new int[userCount];
    int communityCount = 0;
    for (int i = 0; i < userCount; i++) {
        int root = communities.find(i), found = 0;
        for (int j = 0; j < communityCount; j++)
            if (roots[j] == root) found = 1;
        if (!found) roots[communityCount++] = root;
    }
    cout << "Number of friend communities: " << communityCount << "\n";
    for (int c = 0; c < communityCount; c++) {
        cout << "Community " << c + 1 << ": ";
        int printed = 0;
        for (int i = 0; i < userCount; i++) {
            if (communities.find(i) == roots[c]) {
                if (printed < 12) cout << users[i].username << " ";
                printed++;
            }
        }
        if (printed > 12) cout << "...";
        cout << " (members: " << printed << ")\n";
    }
    delete[] roots;
}
void SocialNetwork::showUser(int id) const {
    int index = findUserIndex(id);
    if (index == -1) { cout << "User not found.\n"; return; }
    cout << users[index].id << " | " << users[index].username << " | "
         << users[index].displayName << "\n";
}
