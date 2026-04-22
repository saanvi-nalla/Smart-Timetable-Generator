#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "timetable.h"
extern int totalSlots;
extern char* DayNames[];
void setCourse(Cell table[DAYS][MAX_SLOTS],
               int day,
               int slot,
               char *course,
               int type) {

    if(day < 0 || day >= DAYS || slot <= 0 || slot >= MAX_SLOTS) {
        printf("Invalid slot!\n");
        return;
    }

    strcpy(table[day][slot-1].course, course);

    if(type == 1) {           // class
        table[day][slot-1].isTeaching = 1;
        table[day][slot-1].isStudy = 0;
    }
    else if(type == 2) {      // study
        table[day][slot-1].isStudy = 1;
        table[day][slot-1].isTeaching = 0;
    }
    else {                    // free
        table[day][slot-1].isStudy = 0;
        table[day][slot-1].isTeaching = 0;
        strcpy(table[day][slot].course, "Free");
    }
}
void inputAndSaveClasses(Cell table[DAYS][MAX_SLOTS],
                         int totalSlots) {

    FILE *fp = fopen("classes.txt", "w");
    if (!fp) {
        printf("File error\n");
        return;
    }

    int n;
    printf("Enter number of subjects: ");
    scanf("%d", &n);

    for(int i = 0; i < n; i++) {

        char name[50];
        int freq;

        printf("\nSubject %d name: ", i+1);
        scanf("%s", name);

        printf("How many times per week: ");
        scanf("%d", &freq);

        for(int j = 0; j < freq; j++) {

            int d;
            char SLOT[21];

            allotclasses(name, &d, SLOT, j);

            int placed = 0;

            while(!placed) {

                int found = 0;

                for(int s = 0; s < totalSlots; s++) {

                    if(strcmp(SLOT, table[d][s].slot.slot_name) == 0) {

                        found = 1;

                        if(table[d][s].isTeaching || table[d][s].isStudy) {

                            printf("Oops!! This slot is already occupied :(\n");
                            printf("Choose any other slot :)\n");

                            allotclasses(name, &d, SLOT, j);
                            break;  // restart search

                        } else {

                            strcpy(table[d][s].course, name);
                            table[d][s].isTeaching = 1;

                            // save to file ONLY when valid
                            fprintf(fp, "%s %s %s\n",
                                    DayNames[d], SLOT, name);

                            placed = 1;
                            break;
                        }
                    }
                }

                if(!found) {
                    printf("Invalid slot name! Try again.\n");
                    allotclasses(name, &d, SLOT, j);
                }
            }
        }
    }

    fclose(fp);
}
void loadClasses(Cell table[DAYS][MAX_SLOTS]) {

    FILE *fp = fopen("classes.txt", "r");
    if (!fp){
        printf("No saved class schedule found.\n");
        printf("Fill your class schedule !!\n");
        inputAndSaveClasses(table,totalSlots);
        return;
    }

    char day[20];
    char name[50];
    char SLOT[20];
    int found=0;

    while(fscanf(fp, "%s %s %s",day, SLOT, name) != EOF) {
        int d;
        found=1;
        for( d = 0; d < DAYS; d++) {
            if(strcmp(day, DayNames[d]) == 0)
                break;
        }

        for(int s=0;s<totalSlots;s++){
        if(!strcmp(table[d][s].slot.slot_name,SLOT)) {
            table[d][s].isTeaching = 1;
            strcpy(table[d][s].course, name);
        }
    }
}
if(found){
    printf("Classes loaded successfully !!\n");
    fclose(fp);
}
return;
}
void modifySlot(Cell table[DAYS][MAX_SLOTS]) {

    int d, s;
    char name[50];

    printf("Enter day and slot to modify: ");
    scanf("%d %d", &d, &s);

    printf("Enter new course: ");
    scanf("%s", name);

    setCourse(table, d, s, name, 1);
    return;
}
void allotclasses(char* name,int* d,char slot[],int j ){
            printf("\nOccurrence %d of %s\n", j+1, name);

            printf("Day (0-6): ");
            scanf("%d", d);

            printf("Enter slot name of %s on %s:",name,DayNames[*d]);

	        scanf("%s",slot);
}
