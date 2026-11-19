#include <iostream>
#include <queue>
#include <string>
using namespace std;

// Message structure
struct Message {
    int sequenceNumber;
    string content;
};

// Message Queue
class MessageQueue {
private:
    queue<Message> messages;
    int nextSequenceNumber;

public:
    MessageQueue() {
        nextSequenceNumber = 1;
    }

    // Producer sends messages
    void produce(string content) {
        Message msg;

        msg.sequenceNumber = nextSequenceNumber++;
        msg.content = content;

        messages.push(msg);

        cout << "Message Produced: "
             << msg.sequenceNumber
             << " - " << msg.content << "\n";
    }

    // Consumer processes messages in FIFO order
    void consume() {
        if (messages.empty()) {
            cout << "Queue is empty!\n";
            return;
        }

        Message msg = messages.front();
        messages.pop();

        cout << "Processing Message: "
             << msg.sequenceNumber
             << " - " << msg.content << "\n";
    }

    // Display pending messages
    void showQueue() {
        queue<Message> temp = messages;

        cout << "\nPending Messages:\n";

        if (temp.empty()) {
            cout << "Queue is empty!\n";
            return;
        }

        while (!temp.empty()) {
            Message msg = temp.front();
            temp.pop();

            cout << msg.sequenceNumber
                 << " - " << msg.content << "\n";
        }
    }
};

int main() {
    MessageQueue mq;

    // Producer creates messages
    cout << "--- Producing Messages ---\n";

    mq.produce("Deposit Rs. 5000");
    mq.produce("Withdraw Rs. 2000");
    mq.produce("Check Balance");

    // Display queue
    mq.showQueue();

    // Consumer processes messages
    cout << "\n--- Consuming Messages ---\n";

    mq.consume();
    mq.consume();
    mq.consume();

    // Check remaining messages
    mq.showQueue();

    return 0;
}