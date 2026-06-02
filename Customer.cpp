#include "Customer.h"
#include <iomanip>

// konstruktor default
Customer::Customer() : Person() {
    street = "";
    city = "";
    zipCode = "";
}

// konstruktor me parametra - therret konstruktorin e Person
Customer::Customer(int i, string n, string p, string s, string c, string z)
    : Person(i, n, p) {
    street = s;
    city = c;
    zipCode = z;
}

// shfaq klientin ne forme tabele
void Customer::display() const {
    cout << left
         << setw(5)  << id
         << setw(22) << name
         << setw(15) << phone
         << city << endl;
}

// operator << perdoret me cout << customer
ostream& operator<<(ostream& os, const Customer& c) {
    os << c.name << " | " << c.phone << " | " << c.city;
    return os;
}
