#ifndef CALENDAR_SYSTEM_H
#define CALENDAR_SYSTEM_H
#include <gdbm.h>
#define MAX_EVENTS 50
#define MAX_STRING 1024
#define DATA_FILE "calendar.gdbm"

typedef struct {
    int event_ID;
    char event_name[1024];
    char stored_date[1024];
    char event_starttime[1024];
    char event_endtime[1024];
    char event_place[1024];
} Event;
extern Event events[MAX_EVENTS];
extern int events_total;
extern int nextevent_ID; 
void add_event(void);
void view_events(void);
void delete_event(void);
void edit_event(void);
void save_events_to_db(Event events[], int events_total);
void load_events_from_db(Event events[], int *events_total, int *nextevent_ID);
void delete_event_from_db(int event_ID);
#endif
