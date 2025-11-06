#include <stdio.h>
#include "db.h"
#include "utils.h"
#include "grades.h"
#include "ui.h"


void record_grade(void){
    printf("Exam ID: "); int eid=readInt();
    int ei=db_find_exam_index(eid); if (ei<0){ puts("No such exam."); return; }

    printf("Student ID: "); int sid=readInt();
    if (db_find_student_index(sid)<0){ puts("No such student."); return; }

    int m = 0;
    printf("Marks (-1 for absent): "); m=readInt();
    if (m < -1) m = -1;
    if (m > g_exams[ei].maxMarks) m = g_exams[ei].maxMarks;
  // avoid “misleading-indentation” warning

    for (int i=0;i<g_nGrades;i++){
        if (g_grades[i].examId==eid && g_grades[i].studentId==sid){
            g_grades[i].marks=m; puts("Updated marks."); return;
        }
    }
    Grade g; g.examId=eid; g.studentId=sid; g.marks=m;
    g_grades[g_nGrades++]=g; puts("Recorded.");
}
void print_transcript(void){
    printf("Student ID: "); int sid = readInt();
    int si = db_find_student_index(sid);
    if (si < 0){ puts(FG_RED "No such student." RESET); return; }

    char title[96];
    snprintf(title, sizeof title, "Transcript — %s  (#%d)", g_students[si].name, sid);
    ui_title(title);

    ui_table_header("Course  Title", "Best  GPA", 40, 10);

    float total_gpa=0.0f; int counted=0;
    for (int ci=0; ci<g_nCourses; ci++){
        int courseId = g_courses[ci].id;
        int best = -1;

        for (int ei=0; ei<g_nExams; ei++){
            if (g_exams[ei].courseId==courseId){
                for (int gi=0; gi<g_nGrades; gi++){
                    if (g_grades[gi].examId==g_exams[ei].id && g_grades[gi].studentId==sid){
                        if (g_grades[gi].marks > best) best = g_grades[gi].marks;
                    }
                }
            }
        }

        if (best >= 0){
            float gp = gpa_from_marks(best);
            char left[48], right[16];
            snprintf(left,  sizeof left, "%-6s %-28s", g_courses[ci].code, g_courses[ci].title);
            snprintf(right, sizeof right, "%4d  %4.1f", best, gp);
            ui_table_row_lr(left, right, 40, 10);
            total_gpa += gp; counted++;
        }
    }

    puts("");
    if (counted>0) printf(BOLD "Overall GPA: " FG_CYAN "%.2f" RESET "\n", total_gpa / counted);
    else           puts(DIM "No graded courses yet." RESET);
}
