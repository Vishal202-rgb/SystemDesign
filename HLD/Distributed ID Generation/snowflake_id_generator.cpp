#include <chrono>
#include <iostream>
#include <cstdint>
#include <stdexcept>
using namespace std;

class SnowflakeIDGenerator {
private:
    const int64_t epoch = 1704067200000LL; // Jan 1, 2024

    const int machineIdBits = 10;
    const int sequenceBits = 12;

    int64_t machineId;
    int64_t sequence;
    int64_t lastTimestamp;

    // Get current time in milliseconds
    int64_t currentTimeMillis() {
        return chrono::duration_cast<chrono::milliseconds>(
            chrono::system_clock::now().time_since_epoch()
        ).count();
    }

    // Wait until the next millisecond
    int64_t waitNextMillis(int64_t lastTime) {
        int64_t timestamp = currentTimeMillis();

        while (timestamp <= lastTime) {
            timestamp = currentTimeMillis();
        }

        return timestamp;
    }

public:
    SnowflakeIDGenerator(int64_t id) {
        if (id < 0 || id >= (1LL << machineIdBits)) {
            throw invalid_argument("Machine ID must be between 0 and 1023");
        }

        machineId = id;
        sequence = 0;
        lastTimestamp = -1;
    }

    int64_t generateID() {
        int64_t timestamp = currentTimeMillis();

        // Handle clock moving backwards
        if (timestamp < lastTimestamp) {
            throw runtime_error("Clock moved backwards!");
        }

        if (timestamp == lastTimestamp) {
            sequence = (sequence + 1) % (1LL << sequenceBits);

            // Wait if sequence is exhausted
            if (sequence == 0) {
                timestamp = waitNextMillis(lastTimestamp);
            }
        } else {
            sequence = 0;
        }

        lastTimestamp = timestamp;

        // Construct unique 64-bit ID
        return ((timestamp - epoch) << 22)
             | (machineId << 12)
             | sequence;
    }
};

int main() {
    // Different machines use different machine IDs
    SnowflakeIDGenerator server1(1);
    SnowflakeIDGenerator server2(2);
    SnowflakeIDGenerator server3(3);

    cout << "--- Snowflake ID Generation ---\n";

    cout << "Server 1 ID: " << server1.generateID() << "\n";
    cout << "Server 1 ID: " << server1.generateID() << "\n";

    cout << "Server 2 ID: " << server2.generateID() << "\n";
    cout << "Server 3 ID: " << server3.generateID() << "\n";

    return 0;
}
