#include <stdio.h>
#include <string.h>
#include "config.h"
#include "data.h"
#include "flights.h"
#include "seats.h"
#include "fileio.h"

/* Reads one line into buf without the trailing '\n'. Returns 0 at end of
   file. *truncated is set to 1 if the line was longer than the buffer. */
static int readRecordLine(FILE *fp, char *buf, int size, int *truncated)
{
    size_t len;
    int c;

    *truncated = 0;
    if (fgets(buf, size, fp) == NULL) {
        return 0;
    }
    len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else if (!feof(fp)) {
        *truncated = 1;
        while ((c = fgetc(fp)) != '\n' && c != EOF) {
            /* discard the rest of the over-long line */
        }
    }
    return 1;
}

static int isBlankLine(const char *s)
{
    while (*s == ' ' || *s == '\t' || *s == '\r') {
        s++;
    }
    return *s == '\0';
}

/* Writes to "<target>.tmp" first and renames it over the target, so a failed
   write never leaves a half-written data file behind. */
static int writeFileAtomically(const char *target, int (*writer)(FILE *))
{
    char tmpName[256];
    FILE *fp;
    int ok;

    snprintf(tmpName, sizeof(tmpName), "%s.tmp", target);
    fp = fopen(tmpName, "w");
    if (fp == NULL) {
        return 0;
    }
    ok = writer(fp);
    if (fclose(fp) != 0) {
        ok = 0;
    }
    if (!ok) {
        remove(tmpName);
        return 0;
    }
    if (rename(tmpName, target) != 0) {
        /* Some platforms refuse to rename over an existing file. */
        remove(target);
        if (rename(tmpName, target) != 0) {
            remove(tmpName);
            return 0;
        }
    }
    return 1;
}

/* Format: id|origin|destination|time|fare */
static int writeFlights(FILE *fp)
{
    int i;

    for (i = 0; i < flightCount; i++) {
        fprintf(fp, "%d|%s|%s|%s|%.2f\n", flightID[i], flightOrigin[i],
                flightDestination[i], flightTime[i], flightFare[i]);
    }
    return ferror(fp) == 0;
}

/* Format: ref|name|phone|flightID|seat|status|fare
   Preserved lines (records this program could not match) are written first,
   unchanged, so they are never lost. */
static int writeReservations(FILE *fp)
{
    int i;

    for (i = 0; i < preservedCount; i++) {
        fprintf(fp, "%s\n", preservedLines[i]);
    }
    for (i = 0; i < bookingCount; i++) {
        fprintf(fp, "%d|%s|%s|%d|%d|%d|%.2f\n", bookingRef[i], passengerName[i],
                passengerPhone[i], reservationFlight[i], reservationSeat[i],
                reservationStatus[i], reservationFare[i]);
    }
    return ferror(fp) == 0;
}

int saveFlights(void)
{
    if (flightsUnsafe) {
        printf("Error: %s has lines this program could not read, so it will not\n"
               "be overwritten. Fix or remove the bad lines, then restart.\n",
               FLIGHTS_FILE);
        return 0;
    }
    if (!writeFileAtomically(FLIGHTS_FILE, writeFlights)) {
        printf("Error: could not write %s. Data NOT saved.\n", FLIGHTS_FILE);
        return 0;
    }
    return 1;
}

int saveReservations(void)
{
    if (reservationsUnsafe) {
        printf("Error: %s has data this program could not read, so saving is\n"
               "blocked to protect it. Fix the file, then restart.\n",
               RESERVATIONS_FILE);
        return 0;
    }
    if (!writeFileAtomically(RESERVATIONS_FILE, writeReservations)) {
        printf("Error: could not write %s. Data NOT saved.\n", RESERVATIONS_FILE);
        return 0;
    }
    return 1;
}

/* Load flights; use sample data only if no flights file exists yet. */
void loadFlights(void)
{
    FILE *fp = fopen(FLIGHTS_FILE, "r");
    char line[LINE_BUF_LEN];
    char origin[CITY_LEN], dest[CITY_LEN], depTime[TIME_LEN];
    int id, count = 0, s, skipped = 0, truncated = 0;
    float fare;

    flightsUnsafe = 0;
    flightCount = 0;

    if (fp == NULL) {
        initDefaultFlights();   /* first run: create the file */
        saveFlights();
        return;
    }

    while (readRecordLine(fp, line, sizeof(line), &truncated)) {
        if (truncated) {
            skipped++;
            continue;
        }
        if (isBlankLine(line)) {
            continue;
        }
        if (count >= MAX_FLIGHTS) {
            skipped++;          /* more flights than the program supports */
            continue;
        }
        if (sscanf(line, "%d|%29[^|]|%29[^|]|%9[^|]|%f",
                   &id, origin, dest, depTime, &fare) == 5 && fare > 0) {
            flightID[count] = id;
            strcpy(flightOrigin[count], origin);
            strcpy(flightDestination[count], dest);
            strcpy(flightTime[count], depTime);
            flightFare[count] = fare;
            availableSeats[count] = MAX_SEATS;
            for (s = 0; s < MAX_SEATS; s++) {
                seatStatus[count][s] = SEAT_AVAILABLE;
            }
            count++;
        } else {
            skipped++;
        }
    }
    fclose(fp);

    if (skipped > 0) {
        flightsUnsafe = 1;      /* keep the original file untouched */
        printf("Warning: %d flight line(s) could not be used. %s will not be\n"
               "overwritten until they are fixed.\n", skipped, FLIGHTS_FILE);
    }
    if (count == 0) {
        /* The file exists but holds no usable flights. Run on sample data
           for this session, but never overwrite the file. */
        initDefaultFlights();
        flightsUnsafe = 1;
    } else {
        flightCount = count;
    }
}

/* Load reservations. Valid records go into memory. Records that cannot be
   matched to a current flight and seat are kept verbatim so saving never
   deletes them. */
void loadReservations(void)
{
    FILE *fp = fopen(RESERVATIONS_FILE, "r");
    char line[LINE_BUF_LEN];
    char name[NAME_LEN], phone[PHONE_LEN];
    int ref, flight, seat, status, fi, parsed, valid;
    int skipped = 0, truncated = 0;
    float fare;

    bookingCount = 0;
    preservedCount = 0;
    reservationsUnsafe = 0;
    nextBookingRef = FIRST_BOOKING_REF;
    if (fp == NULL) {
        return;                      /* first run: no file yet */
    }

    while (readRecordLine(fp, line, sizeof(line), &truncated)) {
        if (truncated) {
            /* Cannot keep or parse a cut-off line, so block saving. */
            reservationsUnsafe = 1;
            skipped++;
            continue;
        }
        if (isBlankLine(line)) {
            continue;
        }

        /* Reserve the reference even for records we keep verbatim, so new
           bookings never reuse a number that is already in the file. */
        if (sscanf(line, "%d|", &ref) == 1 && ref >= nextBookingRef) {
            nextBookingRef = ref + 1;
        }

        parsed = sscanf(line, "%d|%49[^|]|%19[^|]|%d|%d|%d|%f",
                        &ref, name, phone, &flight, &seat, &status, &fare);
        valid = (parsed == 7)
            && findFlightIndex(flight, &fi)
            && isSeatNumberValid(seat)
            && (status == RES_ACTIVE || status == RES_CANCELLED)
            && !(status == RES_ACTIVE && seatStatus[fi][seat - 1] == SEAT_BOOKED)
            && bookingCount < MAX_BOOKINGS;

        if (valid) {
            bookingRef[bookingCount] = ref;
            strcpy(passengerName[bookingCount], name);
            strcpy(passengerPhone[bookingCount], phone);
            reservationFlight[bookingCount] = flight;
            reservationSeat[bookingCount] = seat;
            reservationStatus[bookingCount] = status;
            reservationFare[bookingCount] = fare;
            if (status == RES_ACTIVE) {
                markSeatBooked(&seatStatus[fi][seat - 1]);
            }
            bookingCount++;
        } else {
            skipped++;
            if (preservedCount < MAX_PRESERVED) {
                snprintf(preservedLines[preservedCount],
                         sizeof(preservedLines[0]), "%s", line);
                preservedCount++;
            } else {
                reservationsUnsafe = 1;   /* no room to keep it safely */
            }
        }
    }
    fclose(fp);
    recalculateAvailability();

    printf("Loaded %d reservation(s) from %s.\n", bookingCount, RESERVATIONS_FILE);
    if (skipped > 0) {
        printf("Warning: %d record(s) do not match a current flight or seat.\n"
               "They are kept unchanged in %s.\n", skipped, RESERVATIONS_FILE);
    }
    if (reservationsUnsafe) {
        printf("Warning: saving is blocked for %s until the file is fixed.\n",
               RESERVATIONS_FILE);
    }
}
