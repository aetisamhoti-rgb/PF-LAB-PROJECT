#ifndef SEATS_H
#define SEATS_H

void displaySeatMap(int flightIndex);
void displaySeats(void);
int  isSeatNumberValid(int seatNumber);
int  isSeatFree(int flightIndex, int seatNumber);
void markSeatBooked(int *seat);
void markSeatAvailable(int *seat);
int  updateAvailableSeats(int *count, int change);
void recalculateAvailability(void);

#endif
