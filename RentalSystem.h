#pragma once// - alternativ moderne e ifndef define dhe endif
#include "Customer.h"
#include "Car.h"
#include "RentalRecord.h"

const int MAX_CARS      = 50;
const int MAX_CUSTOMERS = 50;
const int MAX_RENTALS   = 100;

// klasa kryesore qe menaxhon gjithe sistemin
class RentalSystem {
private:
    string agencyName;
    Car          cars[MAX_CARS];
    Customer     customers[MAX_CUSTOMERS];
    RentalRecord rentals[MAX_RENTALS];
    int numCars;
    int numCustomers;
    int numRentals;

public:
    RentalSystem(string name);

    void addCar();
    void addCustomer();
    void rentCar();
    void returnCar();

    // perdor polimorfizem - therret display() nga Person
    void displayCustomers() const;
    void displayCars()      const;
    void displayRentals()   const;

    // shkruan dhe lexon skedaret
    void saveToFile()   const;
    void loadFromFile();

    void initSampleData();
};
