#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib> // For rand()
#include <ctime>   // For seeding rand()

int main() {
    std::ifstream inputFile("tasks.csv");
    std::ofstream outputFile("tasks_expanded.csv");

    if (!inputFile.is_open()) {
        std::cerr << "Error: Could not open input file tasks.csv" << std::endl;
        return 1;
    }

    if (!outputFile.is_open()) {
        std::cerr << "Error: Could not create output file tasks_expanded.csv" << std::endl;
        return 1;
    }

    std::string line;

    // Seed the random number generator
    std::srand(std::time(0));

    // Copy the header line
    if (std::getline(inputFile, line)) {
        outputFile << line << std::endl;
    }

    int id = 1;
    int start_time = 0;

    for (int i = 0; i < 1000; ++i) {
        int x = std::rand();
        int y = std::rand();
        int z = std::rand();

        int burst_time = y % 100;
        int termination_time = z % 100;
        start_time += x % 5;

        outputFile << id << "," << start_time << "," << burst_time << "," << termination_time << std::endl;

        id++;
    }

    inputFile.close();
    outputFile.close();

    std::cout << "File expanded to 1000 lines with random values and saved as tasks_expanded.csv" << std::endl;

    return 0;
}