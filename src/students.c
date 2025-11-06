// students.c — CRUD for students
#include <stdio.h>
#include "db.h"
#include "utils.h"
#include "students.h"
#include "ui.h"


void student_add(void){
    if (g_nStudents>=MAX_STUDENTS){ puts("Student limit reached."); return; }
    Student s; s.id = g_nextStudentId++;
    printf("Name: ");  readStr(s.name, STRLEN);
    printf("Email: "); readStr(s.email, STRLEN);
    printf("Year (1-4): "); s.year=readInt();
    g_students[g_nStudents++]=s; printf("Added student #%d\n", s.id);
}

void student_list(void){
    ui_title("Students");
    printf(DIM "Total: %d" RESET "\n\n", g_nStudents);
    ui_table_header("ID   Name", "Year / Email", 34, 28);

    for (int i=0;i<g_nStudents;i++){
        char left[40], right[64];
        snprintf(left,  sizeof left, "%-5d %-24s", g_students[i].id, g_students[i].name);
        snprintf(right, sizeof right, "%d / %s", g_students[i].year, g_students[i].email);
        ui_table_row_lr(left, right, 34, 28);
    }
}

