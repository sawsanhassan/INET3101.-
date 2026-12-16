#include <stdio.h>
#include "calender_systems.h"

int main(void) {
    int stored_menuoption;
    load_events_from_db(events, &events_total, &nextevent_ID);
    printf("Welcome to the Calendar Management System!\n");
    while (1) {
        printf("\nMenu:\n");
        printf("1. Add Event\n");
        printf("2. View Events\n");
        printf("3. Delete Event\n");
        printf("4. Edit Event\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &stored_menuoption);
        getchar(); // Consume the newline character left by scanf

        switch (stored_menuoption) {
            case 1:
                add_event();
                break;
            case 2:
                view_events();
                break;
            case 3:
                delete_event();
                break;
            case 4:
                edit_event();
                break;
            case 5:
                printf("Exiting the program.\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}
