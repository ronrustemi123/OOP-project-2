#pragma once // - alternativ moderne e ifndef define dhe endif
#include "Car.h"
#include <string>

// ruan te dhenat e nje qiraje
struct RentalRecord {
    int    customerID;
    string customerName;
    Car    car;
    int    startDay;
    int    endDay;
    double totalCost;

    RentalRecord();
    RentalRecord(int cid, string cname, Car c, int start, int end, double cost);
};
