#include <iostream>
#include <unordered_map>
using namespace std;

class Cache {
    unordered_map<string, string> data;

public:
    string getUser(string id) {

        // Step 1: Check cache
        if (data.find(id) != data.end()) {
            cout << "Cache Hit\n";
            return data[id];
        }

        // Step 2: Check database
        cout << "Database Checking...\n";

        // Simulated database
        if (id == "101") {
            data[id] = "Vishal";
            return "Vishal";
        }

        // Step 3: Store negative result
        data[id] = "NOT_FOUND";

        return "User Not Found";
    }
};

int main() {
    Cache cache;

    cout << cache.getUser("999") << endl;
    cout << cache.getUser("999") << endl;

    return 0;
}