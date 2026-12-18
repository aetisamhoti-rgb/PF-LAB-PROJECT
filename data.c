#include "data.h"

int   flightID[MAX_FLIGHTS];
char  flightOrigin[MAX_FLIGHTS][CITY_LEN];
char  flightDestination[MAX_FLIGHTS][CITY_LEN];
char  flightTime[MAX_FLIGHTS][TIME_LEN];
float flightFare[MAX_FLIGHTS];
int   flightCount = 0;

int   seatStatus[MAX_FLIGHTS][MAX_SEATS];
int   availableSeats[MAX_FLIGHTS];

int   bookingRef[MAX_BOOKINGS];
char  passengerName[MAX_BOOKINGS][NAME_LEN];
char  passengerPhone[MAX_BOOKINGS][PHONE_LEN];
int   reservationFlight[MAX_BOOKINGS];
int   reservationSeat[MAX_BOOKINGS];
int   reservationStatus[MAX_BOOKINGS];
float reservationFare[MAX_BOOKINGS];
int   bookingCount   = 0;
int   nextBookingRef = FIRST_BOOKING_REF;

char  preservedLines[MAX_PRESERVED][LINE_BUF_LEN];
int   preservedCount = 0;

int   flightsUnsafe      = 0;
int   reservationsUnsafe = 0;
