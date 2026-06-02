#include "RentalRecord.h"

RentalRecord::RentalRecord() {
    customerID   = 0;
    customerName = "";
    startDay     = 0;
    endDay       = 0;
    totalCost    = 0.0;
}

RentalRecord::RentalRecord(int cid, string cname, Car c, int start, int end, double cost) {
    customerID   = cid;
    customerName = cname;
    car          = c;
    startDay     = start;
    endDay       = end;
    totalCost    = cost;
}
