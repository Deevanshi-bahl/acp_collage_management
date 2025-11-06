// exams.c — exam scheduling + clash detection
#include <stdio.h>
#include <string.h>
#include "db.h"
#include "utils.h"
#include "exams.h"
#include "ui.h"


int course_has_exam_clash(int courseId, ExamTime t){
    for (int i=0;i<g_nExams;i++){
        Exam e = g_exams[i];
        if (e.when.y==t.y && e.when.m==t.m && e.when.d==t.d && e.when.slot==t.slot){
            // any overlapping student?
            for (int a=0;a<g_nEnrolls;a++) if (g_enrolls[a].courseId==courseId && g_enrolls[a].status==0){
                for (int b=0;b<g_nEnrolls;b++) if (g_enrolls[b].courseId==e.courseId && g_enrolls[b].status==0){
                    if (g_enrolls[a].studentId==g_enrolls[b].studentId) return 1;
                }
            }
        }
    }
    return 0;
}

void schedule_exam(void){
    printf("Course ID: "); int cid=readInt(); if (db_find_course_index(cid)<0){ puts("No such course."); return; }
    Exam e; e.id=g_nextExamId++; e.courseId=cid; e.maxMarks=100; strcpy(e.room,"R-101");
    printf("Date (YYYY MM DD): "); e.when.y=readInt(); e.when.m=readInt(); e.when.d=readInt();
    printf("Slot (1..4): ");      e.when.slot=readInt();
    printf("Room: ");             readStr(e.room, 32);
    printf("Max marks: ");        e.maxMarks=readInt(); if (e.maxMarks<=0) e.maxMarks=100;
    if (course_has_exam_clash(cid, e.when)) { puts("Clash with another exam for overlapping students."); return; }
    g_exams[g_nExams++]=e; printf("Exam scheduled with id %d.\n", e.id);
}

void list_exams(void){
    ui_title("Exams");
    if (g_nExams==0){ puts(DIM "No exams scheduled." RESET); return; }
    ui_table_header("ID  Course  Date  Slot  Room", "Max", 44, 4);

    for (int i=0;i<g_nExams;i++){
        Exam e = g_exams[i];
        char left[64], right[8];
        snprintf(left,  sizeof left, "%-3d %-6d %04d-%02d-%02d  %d     %-6s",
                 e.id, e.courseId, e.when.y, e.when.m, e.when.d, e.when.slot, e.room);
        snprintf(right, sizeof right, "%d", e.maxMarks);
        ui_table_row_lr(left, right, 44, 4);
    }
}
