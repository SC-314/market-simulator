#include <iostream>
#include <random>
#include <fstream>
#include <cmath>

int main() {
    std::mt19937 rng(0);

    std::normal_distribution<double> dist(0, 0.01);

    double price = 100.0;

    std::ofstream file("prices.csv");
    
    file.precision(10);

    file << "step,price\n";
    for (int i = 0; i <= 1000; i ++) {
        file << i << "," << price << "\n";
        price *= exp(dist(rng));
    }
    file.close();
}