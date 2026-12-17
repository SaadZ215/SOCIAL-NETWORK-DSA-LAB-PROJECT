#ifndef SOCIALNETWORK_H
#define SOCIALNETWORK_H
#include "User.h"
#include "HashTable.h"
#include "Queue.h"
#include "DisjointSet.h"
#include "MaxHeap.h"

class SocialNetwork {
private:
    struct Edge { int friendId; Edge* next; };
    User* users;
    Edge** adjacency;
    int userCount, capacity;
    HashTable usernameIndex;
    Queue bfsQueue;
    DisjointSet communities;
    MaxHeap suggestions;

    int findUserIndex(int id) const;
    bool hasEdge(int a, int b) const;
    void clearEdges();
    void growUsers();
public:
    SocialNetwork(int maxUsers = 2000);
    ~SocialNetwork();
    bool loadData(const char* userFile, const char* friendshipFile);
    bool saveData(const char* userFile, const char* friendshipFile) const;
    int getUserCount() const;
    bool findByUsername(string username, User& result) const;
    bool addUser(int id, string username, string displayName);
    bool addFriend(int id1, int id2);
    bool removeFriend(int id1, int id2);
    int degreeOfSeparation(int startId, int targetId);
    void showMutualFriends(int id1, int id2) const;
    void showTopSuggestions(int userId);
    void showCommunities();
    void showUser(int id) const;
};
#endif
