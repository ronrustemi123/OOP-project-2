#pragma once// - alternativ moderne e ifndef define dhe endif
#include <string>
#include <iostream>
using namespace std;

// klasa per makinen
class Car {
private:
    int id;
    string brand;
    string model;
    int year;
    double dailyRate;
    bool isAvailable;

public:
    Car();
    Car(int id, string brand, string model, int year, double dailyRate, bool available);

    int    getID()          const { return id; }
    string getBrand()       const { return brand; }
    string getModel()       const { return model; }
    int    getYear()        const { return year; }
    double getDailyRate()   const { return dailyRate; }
    bool   getIsAvailable() const { return isAvailable; }
    void   setAvailable(bool a)   { isAvailable = a; }

    // operator == krahason dy makina
    bool operator==(const Car& other) const;

    // operator << per shfaqje te lehte
    friend ostream& operator<<(ostream& os, const Car& car);
};
