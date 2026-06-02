#pragma once// - alternativ moderne e ifndef define dhe endif
#include "Person.h"

// klasa customer trashegon nga Person
class Customer : public Person {
private:
    string street;
    string city;
    string zipCode;

public:
    Customer();
    Customer(int id, string name, string phone, string street, string city, string zip);

    // mbishkruan metodat virtuale te Person
    void display() const override;
    string getType() const override { return "Regular"; }

    string getStreet()  const { return street; }
    string getCity()    const { return city; }
    string getZipCode() const { return zipCode; }

    // operator << per shfaqje te lehte
    friend ostream& operator<<(ostream& os, const Customer& c);
};
