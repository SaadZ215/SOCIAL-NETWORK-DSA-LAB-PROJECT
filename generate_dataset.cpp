#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    srand((unsigned int)time(0));
    const int USER_COUNT = 1000;
    const int FRIENDSHIP_COUNT = 3000;
    ofstream users("data/users.txt");
    ofstream friendships("data/friendships.txt");
    if (!users || !friendships) {
        cout << "Could not create dataset files. Run from the project root folder.\n";
        return 1;
    }

    for (int i = 0; i < USER_COUNT; i++)
        users << i << " user" << i << " Member" << i << "\n";

    int* first = new int[FRIENDSHIP_COUNT];
    int* second = new int[FRIENDSHIP_COUNT];
    int saved = 0;
    while (saved < FRIENDSHIP_COUNT) {
        int a = rand() % USER_COUNT;
        int b = rand() % USER_COUNT;
        if (a == b) continue;
        if (a > b) { int temp = a; a = b; b = temp; }
        bool duplicate = false;
        for (int i = 0; i < saved; i++)
            if (first[i] == a && second[i] == b) { duplicate = true; break; }
        if (!duplicate) {
            first[saved] = a;
            second[saved] = b;
            friendships << a << " " << b << "\n";
            saved++;
        }
    }
    delete[] first;
    delete[] second;
    users.close();
    friendships.close();
    cout << "Generated " << USER_COUNT << " users and "
         << FRIENDSHIP_COUNT << " unique friendships.\n";
    return 0;
}
