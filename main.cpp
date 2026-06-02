/*
    AutoQira   
    Projekt 2 dhe 3

    files
        Person.h / Person.cpp       klasa abstrakte
        Customer.h / Customer.cpp   trashegon Person
        Car.h / Car.cpp             makina me operator == dhe <<
        RentalRecord.h / .cpp       rekord qiraje
        RentalSystem.h / .cpp       sistemi kryesor + file me input dhe output
        main.cpp                    menuja

    konceptet e perdorura
        klasa me konstruktore
        trashegim Customer nga Person
        klasa abstrakte Person me display() pure virtual
        polimorfizem Person& p = customers[i] pastaj p.display()
        operator == per Car dhe operator << per Car dhe Customer
        lexim dhe shkrim ne skedar me fstream
*/

#include "RentalSystem.h"
#include <iostream>
using namespace std;

void displayMenu() {
    cout << "\n===== AutoQira MK =====" << endl;
    cout << "1. Shto Makine"              << endl;
    cout << "2. Shto Klient"              << endl;
    cout << "3. Jep Makine me Qira"       << endl;
    cout << "4. Kthe Makinen"             << endl;
    cout << "5. Shfaq Makinat"            << endl;
    cout << "6. Shfaq Klientet"           << endl;
    cout << "7. Shfaq Qirate"             << endl;
    cout << "8. Ruaj ne Skedar"           << endl;
    cout << "9. Ngarko nga Skedari"       << endl;
    cout << "0. Dil"                      << endl;
    cout << "Zgjidhni: ";
}

int main() {
    RentalSystem system("AutoQira MK");
    system.initSampleData();

    int choice;
    do {
        displayMenu();
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: system.addCar();         break;
            case 2: system.addCustomer();    break;
            case 3: system.rentCar();        break;
            case 4: system.returnCar();      break;
            case 5: system.displayCars();    break;
            case 6: system.displayCustomers(); break;
            case 7: system.displayRentals(); break;
            case 8: system.saveToFile();     break;
            case 9: system.loadFromFile();   break;
            case 0: cout << "Mirupafshim" << endl; break;
            default: cout << "Opsion i gabuar" << endl;
        }
    } while (choice != 0);

    return 0;
}
