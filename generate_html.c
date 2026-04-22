#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "timetable.h"
void generateHTML(Cell table[DAYS][MAX_SLOTS], int total_slots) {

    char *DayNames[] = {
        "Mon","Tue","Wed","Thu","Fri","Sat","Sun"
    };

    FILE *fp = fopen("timetable.html", "w");
    if (!fp) return;

    fprintf(fp,
            "<html><head><title>Timetable</title>"
            "<style>"
            "body { margin:0; font-family: Arial; }"
            "table { margin: 40px auto; border-collapse: collapse; table-layout: fixed; width: 80%%; }"
            "th, td { border: 1px solid black; padding: 10px; text-align: center; height: 80px; }"
            "</style>"
            "</head><body>");
    fprintf(fp, "<h2 style='text-align:center'>Weekly Timetable</h2>");

    fprintf(fp, "<table border='1' cellspacing='0' cellpadding='10' style='border-collapse:collapse; text-align:center;'>");

    // HEADER
    fprintf(fp, "<tr><th>Day</th>");
    for(int s = 0; s < total_slots; s++) {
        fprintf(fp, "<th><b>%s</b><br><b>%s</b></th>",
                table[0][s].slot.slot_name,
                table[0][s].slot.slot_time);
    }
    fprintf(fp, "</tr>");

    //ROWS
    for(int d = 0; d < DAYS; d++) {

        fprintf(fp, "<tr>");
        fprintf(fp, "<td><b>%s</b></td>", DayNames[d]);

        int s = 0;

        while(s < total_slots) {

            Cell current = table[d][s];
            int span = 1;

            //  FIND CONTINUOUS CELLS
            while(s + span < total_slots) {

                Cell next = table[d][s + span];

                int isSameCourse =
                    strcmp(current.course, next.course) == 0;

                int isSameType =
                    current.isTeaching == next.isTeaching &&
                    current.isStudy == next.isStudy;

                int bothFree =
                    !current.isTeaching && !current.isStudy &&
                    !next.isTeaching && !next.isStudy;

                if((isSameCourse && isSameType) || bothFree) {
                    span++;
                } else break;
}

            char base[20], finalColor[20];

            if(current.isTeaching || current.isStudy) {

                getCourseColor(current.course, base);

                if(current.isTeaching)
                    adjustColor(base, finalColor, 0.7);   // darker
                else
                    adjustColor(base, finalColor, 1.3);   // lighter
            }
            else {
                strcpy(finalColor,"white"); // free slots
            }

            // PRINT CELL
            if(current.isTeaching) {

                fprintf(fp,
                    "<td colspan='%d' style='background:%s'>"
                    "<b>%s</b></td>",
                    span,
                    finalColor,
                    current.course);
            }
            else if(current.isStudy) {

                fprintf(fp,
                    "<td colspan='%d' style='background:%s'>"
                    "%s</td>",
                    span,
                    finalColor,
                    current.course);
            }
            else {

                fprintf(fp,
                    "<td colspan='%d' style='background:white;'>"
                    "</td>",
                    span);
            }

            s += span;
        }

        fprintf(fp, "</tr>");
    }

    fprintf(fp, "</table></body></html>");
    fclose(fp);

    printf("Final styled timetable generated successfully!\n");
    printf("Exit and Enter \"explorer.exe timetable.html\" to view your timetable :)\n");
}
