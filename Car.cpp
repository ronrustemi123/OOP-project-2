#include "Car.h"
#include <iomanip>

// konstruktor default
Car::Car() {
    id = 0;
    brand = "";
    model = "";
    year = 0;
    dailyRate = 0.0;
    isAvailable = true;
}

// konstruktor me parametra
Car::Car(int i, string b, string m, int y, double rate, bool avail) {
    id = i;
    brand = b;
    model = m;
    year = y;
    dailyRate = rate;
    isAvailable = avail;
}

// dy makina jane te njejta nese kane te njejten marka dhe model
bool Car::operator==(const Car& other) const {
    return brand == other.brand && model == other.model;
}

// shfaq makinen me cout << car
ostream& operator<<(ostream& os, const Car& car) {
    os << left
       << setw(5)  << car.id
       << setw(12) << car.brand
       << setw(12) << car.model
       << setw(8)  << car.year
       << setw(10) << car.dailyRate
       << (car.isAvailable ? "E lire" : "E zene");
    return os;
}
