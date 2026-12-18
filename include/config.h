#ifndef CONFIG_H
#define CONFIG_H

/* ---------- System limits ---------- */
#define MAX_FLIGHTS      5
#define MAX_SEATS        20
#define SEATS_PER_ROW    5
#define MAX_BOOKINGS     100
#define MAX_PRESERVED    MAX_BOOKINGS   /* unmatched records kept verbatim */

/* ---------- String sizes (include space for '\0') ---------- */
#define CITY_LEN         30
#define TIME_LEN         10
#define NAME_LEN         50
#define PHONE_LEN        20
#define LINE_BUF_LEN    512             /* longest line accepted from a data file */

/* ---------- Booking / fare settings ---------- */
#define FIRST_BOOKING_REF 5001
#define TAX_RATE          0.05f      /* 5% tax added to base fare */

/* ---------- Seat status values ---------- */
#define SEAT_AVAILABLE   0
#define SEAT_BOOKED      1

/* ---------- Reservation status values ---------- */
#define RES_CANCELLED    0
#define RES_ACTIVE       1

/* ---------- Data files ---------- */
#define FLIGHTS_FILE       "flights.txt"
#define RESERVATIONS_FILE  "reservations.txt"

#endif
