# AutoQira - Project Schema

## Files

| File | Description |
|------|-------------|
| Person.h / Person.cpp | abstract class, pure virtual display() and getType() |
| Customer.h / Customer.cpp | inherits Person, has address fields, operator<< |
| Car.h / Car.cpp | car class, operator== and operator<< |
| RentalRecord.h / RentalRecord.cpp | struct that holds one rental |
| RentalSystem.h / RentalSystem.cpp | main class, file I/O, all operations |
| main.cpp | entry point, menu loop |

## Inheritance

```
Person  (abstract)
  └── Customer
```

## OOP Concepts

- **Abstract class** - Person has pure virtual display()
- **Inheritance** - Customer extends Person
- **Polymorphism** - Person& p = customers[i]; p.display()
- **Constructors** - every class has default and parameterized
- **Operator overload** - == for Car, << for Car and Customer
- **File I/O** - fstream, reads and writes cars.txt / customers.txt / rentals.txt
- **Code splitting** - separate .h and .cpp for each class
