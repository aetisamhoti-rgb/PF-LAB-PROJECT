#ifndef DATA_H
#define DATA_H

#include "config.h"

/* Shared parallel arrays. Same index = same flight / same reservation.
   Defined once in data.c; every other module accesses them via extern. */

/* ----- Flights ----- */
extern int   flightID[MAX_FLIGHTS];
extern char  flightOrigin[MAX_FLIGHTS][CITY_LEN];
extern char  flightDestination[MAX_FLIGHTS][CITY_LEN];
extern char  flightTime[MAX_FLIGHTS][TIME_LEN];
extern float flightFare[MAX_FLIGHTS];
extern int   flightCount;

/* ----- Seats (2D: flight index x seat index) ----- */
extern int   seatStatus[MAX_FLIGHTS][MAX_SEATS];
extern int   availableSeats[MAX_FLIGHTS];

/* ----- Reservations ----- */
extern int   bookingRef[MAX_BOOKINGS];
extern char  passengerName[MAX_BOOKINGS][NAME_LEN];
extern char  passengerPhone[MAX_BOOKINGS][PHONE_LEN];
extern int   reservationFlight[MAX_BOOKINGS];
extern int   reservationSeat[MAX_BOOKINGS];
extern int   reservationStatus[MAX_BOOKINGS];
extern float reservationFare[MAX_BOOKINGS];
extern int   bookingCount;
extern int   nextBookingRef;

/* ----- Records that could not be matched on load, kept byte-for-byte so
         saving never deletes them ----- */
extern char  preservedLines[MAX_PRESERVED][LINE_BUF_LEN];
extern int   preservedCount;

/* ----- Safety flags: set when a data file could not be fully understood.
         A flagged file is never overwritten. ----- */
extern int   flightsUnsafe;
extern int   reservationsUnsafe;

#endif
