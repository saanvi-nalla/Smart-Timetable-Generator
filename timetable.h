#include <stdlib.h>
#ifndef TIMETABLE_H
#define TIMETABLE_H
#define DAYS 7
#define MAX_SLOTS 20
typedef struct {
     //User can assign names to study slots (if needed)
    char slot_name[20];
    char slot_time[20];
}Slot;
typedef struct {
    Slot slot;
    char course[50];
    int isStudy;
    int isTeaching;
}Cell;
typedef struct {
    int start;
    int end;
} Slot_TimeRange;
typedef struct {
    char name[50];
    int priority;   // higher = more important
    int remaining;  // how many slots needed
} Subject;
/* -------- FUNCTIONS -------- */

// timetable.c
void createSlots();
void initTable(Cell table[DAYS][MAX_SLOTS]);
void UserActivities(Cell table[DAYS][MAX_SLOTS]);

// classes.c
void inputAndSaveClasses(Cell table[DAYS][MAX_SLOTS], int totalSlots);
void loadClasses(Cell table[DAYS][MAX_SLOTS]);
void setCourse(Cell table[DAYS][MAX_SLOTS], int day, int slot, char *course, int type);
void allotclasses(char* name,int* d,char slot[],int j );

// functions.c
void sortSubjects(Subject sub[], int n);
int isFirstTimeUser();

// generate_html.c
void generateHTML(Cell table[DAYS][MAX_SLOTS], int totalSlots);

void printTable(Cell table[DAYS][MAX_SLOTS],int totalSlots);

// -------- COLOR FUNCTIONS --------
void getCourseColor(char *course, char *color);
void adjustColor(char *base, char *out, float factor);

//--------- SLOT FUNCTIONS --------
int slotFileExists();
void saveSlots();
void loadSlots();
void printSlots();
void appendSlot();

#endif

