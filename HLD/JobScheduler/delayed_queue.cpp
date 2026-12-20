#include <iostream>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <string>

using namespace std;

using Clock = chrono::steady_clock;
using TimePoint = Clock::time_point;

struct Job {
    int id;
    string task;
    TimePoint executeAt;
};

// Min Heap: Earliest job comes first
struct Compare {
    bool operator()(const Job& a, const Job& b) {
        return a.executeAt > b.executeAt;
    }
};

class DelayedQueue {

    priority_queue<Job, vector<Job>, Compare> jobs;

    mutex mtx;
    condition_variable cv;

    bool shutdown = false;

public:

    // Step 1: Add job with delay
    void addJob(int id, string task, int delaySeconds) {

        {
            lock_guard<mutex> lock(mtx);

            Job job;

            job.id = id;
            job.task = task;

            job.executeAt =
                Clock::now() +
                chrono::seconds(delaySeconds);

            jobs.push(job);

            cout << "Job Added: " << id
                 << " | " << task
                 << " | Delay: " << delaySeconds
                 << " seconds\n";
        }

        // Wake scheduler if a new job arrives
        cv.notify_one();
    }

    // Step 2: Scheduler checks the queue
    void start() {

        while (true) {

            unique_lock<mutex> lock(mtx);

            // Wait if queue is empty
            if (jobs.empty()) {

                if (shutdown) {
                    break;
                }

                cv.wait(lock, [&]() {
                    return shutdown || !jobs.empty();
                });

                continue;
            }

            // Get earliest scheduled job
            Job job = jobs.top();

            // Check whether job is ready
            if (Clock::now() < job.executeAt) {

                cv.wait_until(lock, job.executeAt);

                // Recheck queue after waking:
                // A newly added job may have an earlier time.
                continue;
            }

            // Remove ready job
            jobs.pop();

            // Unlock before executing job
            lock.unlock();

            executeJob(job);
        }

        cout << "\nScheduler Stopped!\n";
    }

    // Step 3: Execute job
    void executeJob(Job job) {

        cout << "\nExecuting Job: " << job.id
             << " | Task: " << job.task << endl;

        cout << "Job Completed Successfully!\n";
    }

    // Step 4: Stop scheduler
    void stop() {

        {
            lock_guard<mutex> lock(mtx);
            shutdown = true;
        }

        cv.notify_all();
    }
};

int main() {

    DelayedQueue scheduler;

    // Start scheduler in background
    thread schedulerThread([&]() {
        scheduler.start();
    });

    // Add delayed jobs
    scheduler.addJob(1, "Send Email", 3);

    scheduler.addJob(2, "Payment Reminder", 5);

    scheduler.addJob(3, "Cancel Order", 8);

    // Wait for scheduled jobs
    this_thread::sleep_for(
        chrono::seconds(10)
    );

    // Stop scheduler
    scheduler.stop();

    schedulerThread.join();

    return 0;
}
