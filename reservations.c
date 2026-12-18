#include <stdio.h>
#include <string.h>
#include "config.h"
#include "data.h"
#include "utils.h"
#include "flights.h"
#include "seats.h"
#include "fileio.h"
#include "reservations.h"

/* Returns 1 and sets *foundIndex if the reference exists (any status). */
int findBooking(int ref, int *foundIndex)
{
    int i;

    for (i = 0; i < bookingCount; i++) {
        if (bookingRef[i] == ref) {
            *foundIndex = i;
            return 1;
        }
    }
    return 0;
}

void displayReservation(int index)
{
    int fi;
    float tax, total;

    printf("\n");
    printLine('-', 42);
    printf("Booking Ref : %d\n", bookingRef[index]);
    printf("Status      : %s\n",
           reservationStatus[index] == RES_ACTIVE ? "ACTIVE" : "CANCELLED");
    printf("Passenger   : %s\n", passengerName[index]);
    printf("Phone       : %s\n", passengerPhone[index]);
    if (findFlightIndex(reservationFlight[index], &fi)) {
        printf("Flight      : %d (%s -> %s, %s)\n", flightID[fi],
               flightOrigin[fi], flightDestination[fi], flightTime[fi]);
        calculateFare(flightFare[fi], &tax, &total);
        printf("Base Fare   : PKR %.2f\n", flightFare[fi]);
        printf("Tax (%.0f%%)   : PKR %.2f\n", TAX_RATE * 100, tax);
    }
    printf("Seat        : %d\n", reservationSeat[index]);
    printf("Total Paid  : PKR %.2f\n", reservationFare[index]);
    printLine('-', 42);
}

void bookTicket(void)
{
    int id, fi, seat, idx;
    char name[NAME_LEN], phone[PHONE_LEN];
    float tax, total;

    if (bookingCount >= MAX_BOOKINGS) {
        printf("No more bookings can be stored (limit %d).\n", MAX_BOOKINGS);
        return;
    }
    displayFlights();
    if (!readInt("Enter flight ID: ", &id)) {
        return;
    }
    if (!findFlightIndex(id, &fi)) {
        printf("Unknown flight ID.\n");
        return;
    }
    if (availableSeats[fi] == 0) {
        printf("Flight %d is fully booked.\n", id);
        return;
    }
    displaySeatMap(fi);
    if (!readIntInRange("Enter seat number: ", 1, MAX_SEATS, &seat)) {
        return;
    }
    if (!isSeatFree(fi, seat)) {
        printf("Seat %d is already booked.\n", seat);
        return;
    }
    if (!readName("Passenger name: ", name, NAME_LEN)
        || !readPhone("Phone number: ", phone, PHONE_LEN)) {
        return;
    }

    calculateFare(flightFare[fi], &tax, &total);

    idx = bookingCount;
    bookingRef[idx] = nextBookingRef;
    strcpy(passengerName[idx], name);
    strcpy(passengerPhone[idx], phone);
    reservationFlight[idx] = id;
    reservationSeat[idx] = seat;
    reservationStatus[idx] = RES_ACTIVE;
    reservationFare[idx] = total;

    markSeatBooked(&seatStatus[fi][seat - 1]);
    updateAvailableSeats(&availableSeats[fi], -1);
    bookingCount++;
    nextBookingRef++;

    if (saveReservations()) {
        printf("\nBooking confirmed and saved!\n");
    } else {
        printf("\nBooking confirmed in memory, but saving FAILED.\n");
    }
    displayReservation(idx);
}

void searchReservation(void)
{
    int ref, idx;

    if (!readInt("Enter booking reference: ", &ref)) {
        return;
    }
    if (findBooking(ref, &idx)) {
        displayReservation(idx);
    } else {
        printf("No reservation found with reference %d.\n", ref);
    }
}

/* Reverses BOTH changes made by booking: record status and seat status. */
void cancelReservation(void)
{
    int ref, idx, fi;

    if (!readInt("Enter booking reference to cancel: ", &ref)) {
        return;
    }
    if (!findBooking(ref, &idx)) {
        printf("No reservation found with reference %d.\n", ref);
        return;
    }
    if (reservationStatus[idx] == RES_CANCELLED) {
        printf("Booking %d is already cancelled.\n", ref);
        return;
    }
    if (!findFlightIndex(reservationFlight[idx], &fi)) {
        printf("Error: reservation refers to an unknown flight.\n");
        return;
    }
    reservationStatus[idx] = RES_CANCELLED;
    markSeatAvailable(&seatStatus[fi][reservationSeat[idx] - 1]);
    updateAvailableSeats(&availableSeats[fi], 1);

    if (saveReservations()) {
        printf("Booking %d cancelled. Seat %d on flight %d is available again.\n",
               ref, reservationSeat[idx], reservationFlight[idx]);
    } else {
        printf("Booking cancelled in memory, but saving FAILED.\n");
    }
}

void displayReservations(void)
{
    int i;

    if (bookingCount == 0) {
        printf("\nNo reservations recorded yet.\n");
        return;
    }
    printf("\n");
    printLine('=', 78);
    printf("%-6s %-20s %-13s %-7s %-5s %-10s %s\n",
           "Ref", "Passenger", "Phone", "Flight", "Seat", "Fare", "Status");
    printLine('-', 78);
    for (i = 0; i < bookingCount; i++) {
        printf("%-6d %-20s %-13s %-7d %-5d %-10.2f %s\n",
               bookingRef[i], passengerName[i], passengerPhone[i],
               reservationFlight[i], reservationSeat[i], reservationFare[i],
               reservationStatus[i] == RES_ACTIVE ? "Active" : "Cancelled");
    }
    printLine('=', 78);
}
