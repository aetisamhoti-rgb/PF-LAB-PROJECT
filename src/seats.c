#include <stdio.h>
#include "config.h"
#include "data.h"
#include "utils.h"
#include "flights.h"
#include "seats.h"

/* Nested loops: outer = rows, inner = seats in that row. */
void displaySeatMap(int flightIndex)
{
    int row, col, seat;
    int rows = (MAX_SEATS + SEATS_PER_ROW - 1) / SEATS_PER_ROW;

    printf("\nFlight %d: %s -> %s  (%s)\n", flightID[flightIndex],
           flightOrigin[flightIndex], flightDestination[flightIndex],
           flightTime[flightIndex]);
    printf("Legend: [nn] Available seat number   [XX] Booked\n\n");
    for (row = 0; row < rows; row++) {
        printf("Row %d: ", row + 1);
        for (col = 0; col < SEATS_PER_ROW; col++) {
            seat = row * SEATS_PER_ROW + col;
            if (seat >= MAX_SEATS) {
                break;
            }
            if (seatStatus[flightIndex][seat] == SEAT_BOOKED) {
                printf("[XX] ");
            } else {
                printf("[%02d] ", seat + 1);
            }
        }
        printf("\n");
    }
    printf("\nAvailable seats: %d/%d\n", availableSeats[flightIndex], MAX_SEATS);
}

/* Menu option 2: choose a flight, then show its seat map. */
void displaySeats(void)
{
    int id, index;

    displayFlights();
    if (!readInt("Enter flight ID: ", &id)) {
        return;
    }
    if (!findFlightIndex(id, &index)) {
        printf("Unknown flight ID.\n");
        return;
    }
    displaySeatMap(index);
}

int isSeatNumberValid(int seatNumber)
{
    return seatNumber >= 1 && seatNumber <= MAX_SEATS;
}

/* Validates the seat number before touching the array. */
int isSeatFree(int flightIndex, int seatNumber)
{
    if (!isSeatNumberValid(seatNumber)) {
        return 0;
    }
    return seatStatus[flightIndex][seatNumber - 1] == SEAT_AVAILABLE;
}

/* seat points at one element of seatStatus, so the ORIGINAL changes. */
void markSeatBooked(int *seat)
{
    *seat = SEAT_BOOKED;
}

void markSeatAvailable(int *seat)
{
    *seat = SEAT_AVAILABLE;
}

/* Adds change (+1 / -1) to the original counter; refuses invalid results. */
int updateAvailableSeats(int *count, int change)
{
    int result = *count + change;

    if (result < 0 || result > MAX_SEATS) {
        return 0;
    }
    *count = result;
    return 1;
}

/* Rebuild each flight's free-seat counter from seatStatus. */
void recalculateAvailability(void)
{
    int i, s;

    for (i = 0; i < flightCount; i++) {
        availableSeats[i] = 0;
        for (s = 0; s < MAX_SEATS; s++) {
            if (seatStatus[i][s] == SEAT_AVAILABLE) {
                updateAvailableSeats(&availableSeats[i], 1);
            }
        }
    }
}
