#include <stdio.h>
#include "utils.h"
#include "menu.h"

void displayMenu(void)
{
    printf("\n");
    printLine('=', 40);
    printf(" AIRLINE RESERVATION SYSTEM\n");
    printLine('=', 40);
    printf("1. View Available Flights\n");
    printf("2. View Seat Availability\n");
    printf("3. Book a Ticket\n");
    printf("4. Search Reservation\n");
    printf("5. Cancel Reservation\n");
    printf("6. View All Reservations\n");
    printf("7. Save Records\n");
    printf("0. Exit\n");
    printLine('=', 40);
}
