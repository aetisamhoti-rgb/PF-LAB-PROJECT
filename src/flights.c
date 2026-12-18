#include <stdio.h>
#include <string.h>
#include "config.h"
#include "data.h"
#include "utils.h"
#include "flights.h"

/* Fill the flight arrays with sample data and reset all seats. */
void initDefaultFlights(void)
{
    const int   ids[]     = {101, 102, 103, 104, 105};
    const char *origins[] = {"Karachi", "Karachi", "Lahore", "Islamabad", "Karachi"};
    const char *dests[]   = {"Islamabad", "Lahore", "Dubai", "Karachi", "Dubai"};
    const char *times[]   = {"08:00", "10:30", "13:15", "16:45", "21:00"};
    const float fares[]   = {18500.0f, 16000.0f, 42000.0f, 18500.0f, 38000.0f};
    int i, s;

    flightCount = MAX_FLIGHTS;
    for (i = 0; i < flightCount; i++) {
        flightID[i] = ids[i];
        strcpy(flightOrigin[i], origins[i]);
        strcpy(flightDestination[i], dests[i]);
        strcpy(flightTime[i], times[i]);
        flightFare[i] = fares[i];
        availableSeats[i] = MAX_SEATS;
        for (s = 0; s < MAX_SEATS; s++) {
            seatStatus[i][s] = SEAT_AVAILABLE;
        }
    }
}

void displayFlights(void)
{
    int i;

    printf("\n");
    printLine('=', 66);
    printf("%-6s %-12s %-12s %-7s %-10s %s\n",
           "ID", "From", "To", "Time", "Fare(PKR)", "Seats Free");
    printLine('-', 66);
    for (i = 0; i < flightCount; i++) {
        printf("%-6d %-12s %-12s %-7s %-10.2f %d/%d\n",
               flightID[i], flightOrigin[i], flightDestination[i],
               flightTime[i], flightFare[i], availableSeats[i], MAX_SEATS);
    }
    printLine('=', 66);
}

/* Returns 1 and sets *foundIndex if the flight ID exists, else 0. */
int findFlightIndex(int id, int *foundIndex)
{
    int i;

    for (i = 0; i < flightCount; i++) {
        if (flightID[i] == id) {
            *foundIndex = i;
            return 1;
        }
    }
    return 0;
}

/* Writes tax and total through pointers: total = base + tax. */
void calculateFare(float baseFare, float *tax, float *total)
{
    *tax   = baseFare * TAX_RATE;
    *total = baseFare + *tax;
}
