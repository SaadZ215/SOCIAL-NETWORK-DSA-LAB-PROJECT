#ifndef USER_H
#define USER_H
#include <string>
using namespace std;

struct User {
    int id;
    string username;
    string displayName;
    User() { id = -1; }
    User(int i, string u, string n) {
        id = i;
        username = u;
        displayName = n;
    }
};
#endif
