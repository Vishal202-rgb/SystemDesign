#include <iostream>
#include <unordered_map>
#include <mutex>
#include <thread>
#include <chrono>
using namespace std;

class Cache {
    unordered_map<string, string> data;
    mutex mtx;

public:
    string get(string key) {
        lock_guard<mutex> lock(mtx);

        // Step 1: Check cache
        if (data.find(key) != data.end()) {
            cout << "Cache Hit\n";
            return data[key];
        }

        // Step 2: Cache miss - fetch from database
        cout << "Fetching from Database...\n";
        this_thread::sleep_for(chrono::seconds(2));

        string value = "Vishal's Data";

        // Step 3: Store result in cache
        data[key] = value;

        return value;
    }
};

int main() {
    Cache cache;

    thread t1([&]() {
        cout << cache.get("user1") << endl;
    });

    thread t2([&]() {
        cout << cache.get("user1") << endl;
    });

    thread t3([&]() {
        cout << cache.get("user1") << endl;
    });

    t1.join();
    t2.join();
    t3.join();

    return 0;
}