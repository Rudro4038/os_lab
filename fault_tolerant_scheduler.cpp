#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>
#include <cstdlib>
#include <ctime>

struct Task {
    int id;
    int start_time;
    int burst_time;
    int termination_time;
    int slack_time; // Time available for fault recovery
};

// Comparator for Earliest Deadline First (EDF) scheduling
struct CompareDeadline {
    bool operator()(const Task& t1, const Task& t2) {
        return t1.termination_time > t2.termination_time;
    }
};

void faultTolerantScheduler(const std::string& filePath) {
    std::ifstream file(filePath);
    std::string line;
    std::vector<Task> tasks;

    if (!file.is_open()) {
        std::cerr << "Error: Could not open " << filePath << std::endl;
        return;
    }

    // Skip the header line
    std::getline(file, line);

    // Read and parse tasks from the file
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string val;
        Task t;

        std::getline(ss, val, ','); t.id = std::stoi(val);
        std::getline(ss, val, ','); t.start_time = std::stoi(val);
        std::getline(ss, val, ','); t.burst_time = std::stoi(val);
        std::getline(ss, val, ','); t.termination_time = std::stoi(val);

        t.slack_time = t.termination_time - (t.start_time + t.burst_time);

        if (t.slack_time >= 0) {
            tasks.push_back(t);
        } else {
            std::cout << "[REJECTED] Task ID " << t.id << ": Cannot meet deadline.\n";
        }
    }

    file.close();

    // Sort tasks by termination time (EDF scheduling)
    std::sort(tasks.begin(), tasks.end(), [](const Task& t1, const Task& t2) {
        return t1.termination_time < t2.termination_time;
    });

    std::cout << "\n--- Fault-Tolerant Schedule ---\n";
    std::cout << "ID    Start    Burst    Deadline    Slack    Status\n";
    std::cout << "---------------------------------------------\n";

    for (auto& task : tasks) {
        std::cout << task.id << "\t" << task.start_time << "\t" << task.burst_time << "\t" 
                  << task.termination_time << "\t" << task.slack_time << "\t";

        // Simulate fault tolerance by re-executing the task if slack time allows
        bool fault_occurred = (std::rand() % 2 == 0); // Randomly simulate a fault
        if (fault_occurred) {
            std::cout << "FAULT OCCURRED, RETRYING... ";
            if (task.slack_time >= task.burst_time) {
                task.slack_time -= task.burst_time;
                std::cout << "[RECOVERED]\n";
            } else {
                std::cout << "[FAILED]\n";
                continue;
            }
        } else {
            std::cout << "[SUCCESS]\n";
        }
    }
}

int main() {
    std::srand(std::time(0)); // Seed random number generator
    // std::string filePath = "tasks.csv";
    std::string filePath = "demo_tasks_final.csv";
    faultTolerantScheduler(filePath);
    return 0;
}