#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>

int main() {
    std::ofstream outputFile("demo_tasks_final.csv");

    if (!outputFile.is_open()) {
        std::cerr << "Error: Could not create output file demo_tasks.csv" << std::endl;
        return 1;
    }

    // Seed the random number generator
    std::srand(std::time(0));

    // Write the header line
    outputFile << "id,start_time,burst_time,termination_time" << std::endl;

    int numTasks = 5000; // Number of tasks for demonstration
    int id = 1;
    int start_time = 0;

    for (int i = 0; i < numTasks; ++i) {
        int x = std::rand();
        int y = std::rand();
        int z = std::rand();

        int burst_time = y % 20 + 1; // Burst time between 1 and 20
        int termination_time = start_time + burst_time + (z % 10 + 5); // Ensure termination time is feasible

        outputFile << id << "," << start_time << "," << burst_time << "," << termination_time << std::endl;

        id++;
        start_time += x % 5; // Increment start time by a random value between 0 and 4
    }

    outputFile.close();

    std::cout << "Demo dataset created as demo_tasks.csv with " << numTasks << " tasks." << std::endl;

    return 0;
}