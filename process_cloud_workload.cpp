#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>

struct CloudWorkload {
    std::vector<std::string> columns; // Store all columns as strings
};

void processCloudWorkload(const std::string& filePath) {
    std::ifstream file(filePath);
    std::string line;
    std::vector<CloudWorkload> workloads;

    if (!file.is_open()) {
        std::cerr << "Error: Could not open " << filePath << std::endl;
        return;
    }

    // Read the header line
    if (std::getline(file, line)) {
        std::cout << "Header: " << line << std::endl;
    }

    // Read and parse each line
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string cell;
        CloudWorkload workload;

        // Parse each column
        while (std::getline(ss, cell, ',')) {
            workload.columns.push_back(cell);
        }

        workloads.push_back(workload);
    }

    file.close();

    // Display parsed data
    std::cout << "\n--- Parsed Cloud Workload Data ---\n";
    for (const auto& workload : workloads) {
        for (const auto& column : workload.columns) {
            std::cout << std::setw(15) << column << " ";
        }
        std::cout << std::endl;
    }
}

int main() {
    std::string filePath = "cloud_workload_dataset.csv";
    processCloudWorkload(filePath);
    return 0;
}