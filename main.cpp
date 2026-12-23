#include <iostream>
#include <random>
#include <fstream>
#include <vector>

int main() {
    std::mt19937 rng(0);
    std::normal_distribution<double> dist(0, 1);

    std::ofstream file("prices.csv");
    file.precision(15);
    file << "step, price" << std::endl;

    double price = 100;
    for (int i = 0; i < 100; i++) {
        file << i << ", " << price << std::endl;
        price += dist(rng);
    }
}