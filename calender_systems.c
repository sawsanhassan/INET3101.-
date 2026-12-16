#include "calender_systems.h"
#include <stdio.h>
#include <stdlib.h>
#include <gdbm.h>
#include <string.h>

Event events[MAX_EVENTS];
int events_total = 0;
int nextevent_ID = 1;

void add_event(void) {
    if (events_total >= MAX_EVENTS) {
        printf("Cannot add more events. Maximum limit reached.\n");
        return;
    }

    Event new_event;
    new_event.event_ID = nextevent_ID++;

    printf("Enter event name: ");
    fgets(new_event.event_name, sizeof(new_event.event_name), stdin);
    new_event.event_name[strcspn(new_event.event_name, "\n")] = 0; // Remove newline character

    printf("Enter event date (YYYY-MM-DD): ");
    fgets(new_event.stored_date, sizeof(new_event.stored_date), stdin);
    new_event.stored_date[strcspn(new_event.stored_date, "\n")] = 0; // Remove newline character

    printf("Enter event start time (HH:MM): ");
    fgets(new_event.event_starttime, sizeof(new_event.event_starttime), stdin);
    new_event.event_starttime[strcspn(new_event.event_starttime, "\n")] = 0; // Remove newline character

    printf("Enter event end time (HH:MM): ");
    fgets(new_event.event_endtime, sizeof(new_event.event_endtime), stdin);
    new_event.event_endtime[strcspn(new_event.event_endtime, "\n")] = 0; // Remove newline character

    printf("Enter event place: ");
    fgets(new_event.event_place, sizeof(new_event.event_place), stdin);
    new_event.event_place[strcspn(new_event.event_place, "\n")] = 0; // Remove newline character

    events[events_total] = new_event;
    events_total = events_total + 1;
    save_events_to_db(events, events_total);
    printf("Event added successfully!\n");
}
void view_events(void) {
    if (events_total == 0) {
        printf("No events to show.\n");
        return;
    }

    printf("List of Events:\n");
    for (int i = 0; i < events_total; i++) {
        printf("Event ID: %d\n", events[i].event_ID);
        printf("Event Name: %s\n", events[i].event_name);
        printf("Event Date: %s\n", events[i].stored_date);
        printf("Event Start Time: %s\n", events[i].event_starttime);
        printf("Event End Time: %s\n", events[i].event_endtime);
        printf("Event Place: %s\n", events[i].event_place);
        printf("-------------------------\n");
    }
}
void delete_event(void) {
    int stored_ID; 
    if (events_total == 0) {
        printf("No events to delete.\n");
        return;
    }
    printf("Enter the Event ID to delete: ");
    scanf("%d", &stored_ID);
    getchar();

    if (stored_ID < 1 || stored_ID >= nextevent_ID) {
        printf("Invalid Event ID.\n");
        return;
    }
    for (int i = 0; i < events_total; i++) {
        if (events[i].event_ID == stored_ID) {
            for (int j = i; j < events_total - 1; j++) {
                events[j] = events[j + 1];
            }
            events_total = events_total - 1;
            delete_event_from_db(stored_ID);
            save_events_to_db(events, events_total);
            printf("Event deleted successfully.\n");
            return;
        }
    }
    printf("Event ID not found.\n");

}
void edit_event(void) {
    int stored_ID;
    if (events_total == 0) {
        printf("No events to edit.\n");
        return;
    
    
}
printf("Enter Event ID to edit: ");
    scanf("%d", &stored_ID);
    getchar(); 
    if (stored_ID < 1 || stored_ID >= nextevent_ID) {
        printf("Invalid Event ID.\n");
        return;
    }
    for (int i = 0; i < events_total; i++) {
        if (events[i].event_ID == stored_ID) {
            printf("Editing Event ID: %d\n", events[i].event_ID);
            printf("Enter new event name (current: %s): ", events[i].event_name);
            fgets(events[i].event_name, sizeof(events[i].event_name), stdin);
            events[i].event_name[strcspn(events[i].event_name, "\n")] = 0; 
            printf("Enter new event date (current: %s): ", events[i].stored_date);
            fgets(events[i].stored_date, sizeof(events[i].stored_date), stdin); 
            events[i].stored_date[strcspn(events[i].stored_date, "\n")] = 0;    
            printf("Enter new event start time (current: %s): ", events[i].event_starttime);
            fgets(events[i].event_starttime, sizeof(events[i].event_starttime), stdin);
            events[i].event_starttime[strcspn(events[i].event_starttime, "\n")] = 0; 
            printf("Enter new event end time (current: %s): ", events[i].event_endtime);
            fgets(events[i].event_endtime, sizeof(events[i].event_endtime), stdin);
            events[i].event_endtime[strcspn(events[i].event_endtime, "\n")] = 0; 
            printf("Enter new event place (current: %s): ", events[i].event_place);
            fgets(events[i].event_place, sizeof(events[i].event_place), stdin);
            events[i].event_place[strcspn(events[i].event_place, "\n")] = 0; 
            save_events_to_db(events, events_total);
            printf("Event updated successfully.\n");
            return;
        }
    }
    printf("Event ID not found.\n");
}
void save_events_to_db(Event events[], int events_total) {
    GDBM_FILE database;
    database = gdbm_open(DATA_FILE, 0, GDBM_WRCREAT, 0666, NULL);
    if (database == NULL) {
        printf("Error opening database.\n");
        return;
    }
    for (int i = 0; i < events_total; i++) {
        char key_str[20];
        sprintf(key_str, "%d", events[i].event_ID);
        datum key, value;
        key.dptr = key_str;
        key.dsize = strlen(key_str) + 1;
        value.dptr = (char *)&events[i];
        value.dsize = sizeof(Event);
        gdbm_store(database, key, value, GDBM_REPLACE); 
    }    
    gdbm_close(database);   

}
void load_events_from_db(Event events[], int *events_total, int *nextevent_ID) {
    GDBM_FILE database;
    database = gdbm_open(DATA_FILE, 0, GDBM_READER, 0666, NULL);
    if (database == NULL) {
        return;
    }
    *events_total = 0;
    *nextevent_ID = 1;

    for (int i = 0; i < MAX_EVENTS; i++) {
        char key_str[20];
        sprintf(key_str, "%d", i + 1);
        datum key, value;
        key.dptr = key_str;
        key.dsize = strlen(key_str) + 1;
        value = gdbm_fetch(database, key);
        if (value.dptr != NULL) {
            if (*events_total < MAX_EVENTS) {
                memcpy(&events[*events_total], value.dptr, sizeof(Event));
                *events_total = *events_total + 1;
                *nextevent_ID = i + 2;
            }
            free(value.dptr);
        }
    }
    gdbm_close(database);
}
void delete_event_from_db(int event_ID) {
    GDBM_FILE database;
    database = gdbm_open(DATA_FILE, 0, GDBM_WRITER, 0666, NULL);
    if (database == NULL) {
        return;
    }
    char key_str[20];
    sprintf(key_str, "%d", event_ID);
    datum key;
    key.dptr = key_str;
    key.dsize = strlen(key_str) + 1;
    gdbm_delete(database, key);
    gdbm_close(database);
}  

    

        
       
