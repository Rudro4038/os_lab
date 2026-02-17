#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

struct Task {
    int id;
    int start_time;
    int burst_time;
    int termination_time;
};

int main() {
    std::ifstream file("tasks.csv");
    std::string line;
    std::vector<Task> tasks;

    if (!file.is_open()) {
        std::cerr << "Error: Could not open tasks.csv" << std::endl;
        return 1;
    }

    // Skip the header line
    std::getline(file, line);

    std::cout << "--- Processing Hard Real-Time Tasks ---\n";
    
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string val;
        Task t;

        std::getline(ss, val, ','); t.id = std::stoi(val);
        std::getline(ss, val, ','); t.start_time = std::stoi(val);
        std::getline(ss, val, ','); t.burst_time = std::stoi(val);
        std::getline(ss, val, ','); t.termination_time = std::stoi(val);

        // Fault Tolerance Logic: Admission Control
        if (t.burst_time > t.termination_time) {
            std::cout << "[TERMINATED] Task ID " << t.id 
                      << ": Burst (" << t.burst_time 
                      << ") exceeds Deadline (" << t.termination_time << ")\n";
        } else {
            std::cout << "[ACCEPTED]   Task ID " << t.id 
                      << ": Scheduled successfully.\n";
            tasks.push_back(t);
        }
    }

    file.close();
    return 0;
}