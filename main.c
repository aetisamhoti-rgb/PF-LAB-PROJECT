#include <stdio.h>
#include "config.h"
#include "utils.h"
#include "menu.h"
#include "flights.h"
#include "seats.h"
#include "reservations.h"
#include "fileio.h"

int main(void)
{
    int choice = -1;

    loadFlights();
    loadReservations();

    do {
        displayMenu();
        if (!readInt("Enter your choice: ", &choice)) {
            printf("\nInput closed. Saving and exiting.\n");
            saveReservations();
            break;
        }
        switch (choice) {
            case 1: displayFlights();        break;
            case 2: displaySeats();          break;
            case 3: bookTicket();            break;
            case 4: searchReservation();     break;
            case 5: cancelReservation();     break;
            case 6: displayReservations();   break;
            case 7:
                if (saveFlights() && saveReservations()) {
                    printf("Records saved.\n");
                }
                break;
            case 0:
                if (saveReservations()) {
                    printf("Records saved. Goodbye!\n");
                } else {
                    printf("Exiting, but records could NOT be saved.\n");
                }
                break;
            default:
                printf("Invalid choice. Please select 0-7.\n");
        }
    } while (choice != 0);

    return 0;
}
