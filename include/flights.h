#ifndef FLIGHTS_H
#define FLIGHTS_H

void initDefaultFlights(void);
void displayFlights(void);
int  findFlightIndex(int id, int *foundIndex);
void calculateFare(float baseFare, float *tax, float *total);

#endif
