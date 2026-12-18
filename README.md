# Airline Reservation System (C, Modular)

Terminal-based PF project. Build and run:

    make
    ./airline

Or without make: `gcc -std=c99 -Wall -Wextra -pedantic -Iinclude src/*.c -o airline`

## Structure
| Module | Header | Source | Responsibility |
|---|---|---|---|
| Config | include/config.h | - | All #define constants |
| Data | include/data.h | src/data.c | Shared parallel arrays |
| Utils | include/utils.h | src/utils.c | Safe input + validation helpers |
| Flights | include/flights.h | src/flights.c | Flight data, display, search, fare calc |
| Seats | include/seats.h | src/seats.c | 2D seat map, pointer seat updates |
| File I/O | include/fileio.h | src/fileio.c | Save/load flights.txt, reservations.txt |
| Reservations | include/reservations.h | src/reservations.c | Book, search, cancel, display |
| Menu | include/menu.h | src/menu.c | Menu display |
| Main | - | src/main.c | Load, menu loop, switch routing |

## Pointer usage
- `markSeatBooked(int *seat)` / `markSeatAvailable(int *seat)` change the original seatStatus element.
- `updateAvailableSeats(int *count, int change)` updates the original free-seat counter.
- `findBooking(int ref, int *foundIndex)` and `findFlightIndex(int id, int *foundIndex)` return found/not-found plus the index.
- `calculateFare(float base, float *tax, float *total)` returns two results through pointers.
- `readInt(const char *prompt, int *value)` and similar input helpers fill the caller's variable.

## Data files (created automatically)
- `flights.txt`: `id|origin|destination|time|fare`
- `reservations.txt`: `ref|name|phone|flightID|seat|status|totalFare` (status 1 = active, 0 = cancelled)
