// courses.c — CRUD for courses
#include <stdio.h>
#include "db.h"
#include "utils.h"
#include "courses.h"
#include "ui.h"


void course_add(void){
    if (g_nCourses>=MAX_COURSES){ puts("Course limit reached."); return; }
    Course c; c.id = g_nextCourseId++; c.prereqCourseId=-1;
    printf("Code (e.g., CS101): "); readStr(c.code, 16);
    printf("Title: ");             readStr(c.title, STRLEN);
    printf("Credits (1-6): ");     c.credits = readInt();
    printf("Capacity (seats): ");  c.capacity = readInt();
    printf("Prereq course ID (-1 if none): "); c.prereqCourseId=readInt();
    g_courses[g_nCourses++]=c; printf("Added course #%d (%s)\n", c.id, c.code);
}

void course_list(void){
    ui_title("Courses");
    printf(DIM "Total: %d" RESET "\n\n", g_nCourses);
    ui_table_header("Code  Title", "Cr  Cap  Prereq", 34, 18);

    for (int i=0;i<g_nCourses;i++){
        char left[40], right[32];
        snprintf(left,  sizeof left, "%-5s %-24s", g_courses[i].code, g_courses[i].title);
        snprintf(right, sizeof right, "%2d  %3d  %4d",
                 g_courses[i].credits, g_courses[i].capacity, g_courses[i].prereqCourseId);
        ui_table_row_lr(left, right, 34, 18);
    }
}
