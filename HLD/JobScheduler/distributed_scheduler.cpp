#include <iostream>
#include <queue>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <string>

using namespace std;

struct Job {
    int id;
    string task;
    int retries = 0;
};

class DistributedScheduler {

    queue<Job> jobQueue;

    mutex mtx;
    condition_variable cv;

    bool shutdown = false;

    // Maximum retry attempts
    const int MAX_RETRIES = 2;

public:

    // Step 1: Add job to scheduler
    void addJob(int id, string task) {

        {
            lock_guard<mutex> lock(mtx);

            jobQueue.push({id, task, 0});

            cout << "Job Added: "
                 << id << " - " << task << endl;
        }

        cv.notify_one();
    }

    // Step 2: Worker picks and executes jobs
    void worker(int workerId) {

        while (true) {

            Job job;

            {
                unique_lock<mutex> lock(mtx);

                // Wait until job arrives or shutdown
                cv.wait(lock, [&]() {
                    return !jobQueue.empty() || shutdown;
                });

                // Stop worker if scheduler is closed
                if (shutdown && jobQueue.empty()) {
                    return;
                }

                // Pick job from queue
                job = jobQueue.front();
                jobQueue.pop();
            }

            // Execute job outside the lock
            cout << "\nWorker " << workerId
                 << " executing Job "
                 << job.id << endl;

            this_thread::sleep_for(
                chrono::seconds(2)
            );

            // Simulate a failed job
            if (job.id == 3 && job.retries < MAX_RETRIES) {

                job.retries++;

                cout << "Job " << job.id
                     << " Failed! Retry "
                     << job.retries << endl;

                // Reinsert job for retry
                {
                    lock_guard<mutex> lock(mtx);
                    jobQueue.push(job);
                }

                cv.notify_one();
            }
            else {

                cout << "Job " << job.id
                     << " Completed by Worker "
                     << workerId << endl;
            }
        }
    }

    // Step 3: Start multiple workers
    void start(int numberOfWorkers) {

        vector<thread> workers;

        for (int i = 1; i <= numberOfWorkers; i++) {

            workers.emplace_back(
                &DistributedScheduler::worker,
                this,
                i
            );
        }

        // Wait for all workers to finish
        for (auto& t : workers) {
            t.join();
        }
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

    DistributedScheduler scheduler;

    // Add jobs
    scheduler.addJob(1, "Send Email");
    scheduler.addJob(2, "Generate Report");
    scheduler.addJob(3, "Process Payment");
    scheduler.addJob(4, "Send Notification");
    scheduler.addJob(5, "Backup Database");

    // Start 3 workers
    thread schedulerThread([&]() {
        scheduler.start(3);
    });

    // Allow jobs to execute
    this_thread::sleep_for(
        chrono::seconds(12)
    );

    // Stop scheduler
    scheduler.stop();

    schedulerThread.join();

    cout << "\nScheduler Stopped!" << endl;

    return 0;
}
