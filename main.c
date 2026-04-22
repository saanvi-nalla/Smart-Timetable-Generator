#include <stdio.h>
#include "timetable.h"

#define DAYS 7
#define MAX_SLOTS 20

extern Slot slot[MAX_SLOTS];
extern int totalSlots;

int main() {

    Cell table[DAYS][MAX_SLOTS];

    int choice;

    // Step 1: slots (always needed)
        if(slotFileExists()) {
        loadSlots();
        }

        else{
            createSlots();
            printf("Slots created successfully!!\n");
        }
            initTable(table);
    
    while(1) {

        printf("\n===== SMART TIMETABLE SYSTEM =====\n");
        printf("1. Enter / Modify Class Schedule\n");
        printf("2. Allocate Study Plan\n");
        printf("3. Modify Slot Manually \n");
        printf("4. Add new Slots/ View slots\n");
        printf("5. View Timetable (Console)\n");
        printf("6. Generate HTML\n");
        printf("7. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:
                loadClasses(table);
                break;

            case 2:
                UserActivities(table);
                printf("Study allocation done!\n");
                break;

            case 3: {
                int d, s;
                char name[50];
                int type;

                printf("Enter day and slot: ");
                scanf("%d %d", &d, &s);

                printf("Enter course name: ");
                scanf("%s", name);

                printf("Type (1=Class, 2=Study, 0=Free): ");
                scanf("%d", &type);

                setCourse(table, d, s, name, type);
                break;
            }
            case 4:
                while(1){
                   int opt;
                   printf("\n1. Add Slot\n2. View Slots\n3. Continue\nOption: ");
                   scanf("%d", &opt);

                    if(opt == 1)
                        appendSlot();
                    else if(opt == 2)
                        printSlots();
                    else{
                        break;
                    }
                }
                break;

            case 5:
                printTable(table, totalSlots);
                break;

            case 6:
                generateHTML(table, totalSlots);
                break;

            case 7:
                printf("Exiting...\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
