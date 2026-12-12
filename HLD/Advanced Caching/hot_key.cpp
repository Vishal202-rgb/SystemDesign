#include <iostream>
#include <vector>
using namespace std;

class HotKeyHandler {
    vector<string> replicas;
    int current = 0;

public:
    HotKeyHandler() {
        replicas = {
            "Redis_Replica_1",
            "Redis_Replica_2",
            "Redis_Replica_3"
        };
    }

    string getReplica() {

        // Round Robin selection
        string selected = replicas[current];

        current = (current + 1) % replicas.size();

        return selected;
    }
};

int main() {
    HotKeyHandler handler;

    for (int i = 1; i <= 9; i++) {
        cout << "Request " << i
             << " -> "
             << handler.getReplica()
             << endl;
    }

    return 0;
}