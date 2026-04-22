#include <stdio.h>
#include "timetable.h"
extern int totalSlots;
extern Slot slot[];

//Bubble Sort 
void sortSubjects(Subject sub[], int n) {
    for(int i = 0; i < n - 1; i++) {
        for(int j = 0; j < n - i - 1; j++) {
            if(sub[j].priority < sub[j+1].priority) {
                Subject temp = sub[j];
                sub[j] = sub[j+1];
                sub[j+1] = temp;
            }
        }
    }
}

int isFirstTimeUser() {

    FILE *fp = fopen("classes.txt", "r");

    if(fp == NULL)
        return 1;   // first time

    fclose(fp);
    return 0;       // not first time
}

void getCourseColor(char *course, char *color) {

    int hash = 0;

    // simple hash from course name
    for(int i = 0; course[i] != '\0'; i++) {
        hash = (hash * 31 + course[i]) % 256;
    }

    // generate RGB values
    int r = (hash * 3) % 200 + 30;
    int g = (hash * 7) % 200 + 30;
    int b = (hash * 11) % 200 + 30;

    // convert to hex color string
    sprintf(color, "#%02x%02x%02x", r, g, b);
}

void adjustColor(char *base, char *out, float factor) {

    int r, g, b;

    // read hex color
    sscanf(base, "#%02x%02x%02x", &r, &g, &b);

    // adjust brightness
    r = (int)(r * factor);
    g = (int)(g * factor);
    b = (int)(b * factor);

    // clamp values to 0–255
    if(r > 255) r = 255;
    if(g > 255) g = 255;
    if(b > 255) b = 255;

    if(r < 0) r = 0;
    if(g < 0) g = 0;
    if(b < 0) b = 0;

    // convert back to hex
    sprintf(out, "#%02x%02x%02x", r, g, b);
}

int slotFileExists() {
    FILE *fp = fopen("slots.txt", "r");
    if(fp == NULL) return 0;
    fclose(fp);
    return 1;
}

void saveSlots() {
    FILE *fp = fopen("slots.txt", "w");

    for(int i = 0; i < totalSlots; i++) {
        fprintf(fp, "%s %s\n",
                slot[i].slot_name,
                slot[i].slot_time);
    }

    fclose(fp);
}

void printSlots() {
    printf("\n---- SLOT LIST ----\n");

    for(int i = 0; i < totalSlots; i++) {
        printf("%d. %s (%s)\n",
               i,
               slot[i].slot_name,
               slot[i].slot_time);
    }
}

void loadSlots() {
    FILE *fp = fopen("slots.txt", "r");

    totalSlots = 0;

    while(fscanf(fp, "%s %s",
           slot[totalSlots].slot_name,
           slot[totalSlots].slot_time) != EOF) {

        totalSlots++;
    }

    fclose(fp);

    printf("Slots loaded successfully!\n");
}

void appendSlot() {

    FILE *fp = fopen("slots.txt", "a");
    if(totalSlots >= MAX_SLOTS) {
    printf("Max slots reached!\n");
    return;
    }

    printf("Enter slot name: ");
    scanf("%s", slot[totalSlots].slot_name);

    printf("Enter slot time: ");
    scanf("%s", slot[totalSlots].slot_time);

    fprintf(fp, "%s %s\n",
            slot[totalSlots].slot_name,
            slot[totalSlots].slot_time);

    totalSlots++;

    fclose(fp);

    printf("Slot added successfully!!\n");
}