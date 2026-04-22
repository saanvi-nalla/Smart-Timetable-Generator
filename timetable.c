#include <stdio.h>
#include <string.h>
#include "timetable.h"
#define MAX_SLOTS 20
#define DAYS 7
int totalSlots;
Slot slot[MAX_SLOTS];
//----ENUM------
enum Day{Mon,Tue,Wed,Thu,Fri,Sat,Sun};
char* DayNames[]={"Monday","Tuesday","Wednesday","Thursday","Friday","Saturday","Sunday"};

// -------- SLOT CREATION --------

void createSlots() {

    printf("Enter total number of slots: ");
    scanf("%d", &totalSlots);

    for(int i = 0; i < totalSlots; i++) {

        printf("Enter slot name (or - if none): ");
        scanf("%s", slot[i].slot_name);

        printf("Enter slot time (e.g. 10:00-10:50/14:00-14:50): ");
        scanf("%s", slot[i].slot_time);
    }
    saveSlots();
}

// -------- TABLE --------

void initTable(Cell table[DAYS][MAX_SLOTS]) {
    for(int d = 0; d < DAYS; d++) {
        for(int s = 0; s < MAX_SLOTS; s++) {
            table[d][s].isTeaching = 0;
            table[d][s].isStudy = 0;
        }
    }
    for(int d = 0; d < DAYS; d++) {
    for(int s = 0; s < totalSlots; s++) {
        table[d][s].slot = slot[s];
    }
}
return;
}

void UserActivities(Cell table[DAYS][MAX_SLOTS]) {

    int n;
    printf("Enter number of subjects: ");
    scanf("%d", &n);
    Subject sub[20];
    for(int i = 0; i < n; i++) {
        printf("\nSubject %d name: ", i+1);
        scanf("%s", sub[i].name);

        printf("Priority (higher = more important): ");
        scanf("%d", &sub[i].priority);

        printf("Slots required per week: ");
        scanf("%d", &sub[i].remaining);
    }
    int perDay[20];

  for(int i = 0; i < n; i++) {
    perDay[i] = sub[i].remaining / DAYS;

    if(perDay[i] == 0 && sub[i].remaining > 0)
        perDay[i] = 1;
  }
    // SORT BY PRIORITY
    sortSubjects(sub, n);

    // ALLOCATION
    for(int day = 0; day < DAYS; day++) {

    int s = 0;

    for(int i = 0; i < n; i++) {

        int give = perDay[i];

        while(give > 0 && s < totalSlots) {

            if(!table[day][s].isTeaching &&
               !table[day][s].isStudy) {

                table[day][s].isStudy = 1;
                strcpy(table[day][s].course, sub[i].name);

                give--;
            }

            s++;
        }
    }
}
}
    void printTable(Cell table[DAYS][MAX_SLOTS], int totalSlots) {

    printf("\n\n========= WEEKLY TIMETABLE =========\n\n");

    // Header row
    printf("%s |", "Day");

    for(int s = 0; s < totalSlots; s++) {
        printf("%s |", table[0][s].slot.slot_name);
    }
    printf("\n");
    printf("\t\t---------------\t\t");
    printf("\n");

    // Rows
    for(int d = 0; d < DAYS; d++) {

        printf("%s ", DayNames[d]);

        for(int s = 0; s < totalSlots; s++) {

            if(table[d][s].isTeaching)
                printf("%s ", table[d][s].course);
            else if(table[d][s].isStudy)
                printf("%s ", table[d][s].course);
            else
                printf("%s ", "Free");
        }

        printf("\n");
    }

    printf("\n");
}