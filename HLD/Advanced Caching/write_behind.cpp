#include <iostream>
#include <unordered_map>
#include <queue>
using namespace std;

class WriteBehindCache {

    unordered_map<int, string> cache;
    queue<pair<int, string>> writeQueue;

public:

    // Step 1: Update cache
    void updateCache(int id, string value) {

        cache[id] = value;

        // Add pending database update
        writeQueue.push({id, value});

        cout << "Cache Updated: " << value << endl;
    }

    // Step 2: Write pending updates to database
    void flushToDatabase() {

        while (!writeQueue.empty()) {

            auto record = writeQueue.front();
            writeQueue.pop();

            cout << "Database Updated: ID = "
                 << record.first
                 << ", Value = "
                 << record.second
                 << endl;
        }
    }
};

int main() {

    WriteBehindCache system;

    system.updateCache(1, "Vishal");
    system.updateCache(2, "Rahul");
    system.updateCache(3, "Aman");

    cout << "\nFlushing data to Database...\n";

    system.flushToDatabase();

    return 0;
}