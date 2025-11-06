// enrollments.c — enroll/drop/waitlist + prereq checks
#include <stdio.h>
#include "db.h"
#include "utils.h"
#include "enrollments.h"
#include "ui.h"


int count_active_enrollments(int courseId){
    int c=0; for(int i=0;i<g_nEnrolls;i++)
        if(g_enrolls[i].courseId==courseId && g_enrolls[i].status==0) c++;
    return c;
}

int enroll_is_enrolled(int studentId, int courseId){
    for (int i=0;i<g_nEnrolls;i++)
        if (g_enrolls[i].studentId==studentId && g_enrolls[i].courseId==courseId && g_enrolls[i].status!=2)
            return 1;
    return 0;
}

int student_has_passed_course(int studentId, int courseId){
    // passed if any exam of course with marks >= 40% of max
    for (int i=0;i<g_nExams;i++) if (g_exams[i].courseId==courseId){
        for (int j=0;j<g_nGrades;j++)
            if (g_grades[j].examId==g_exams[i].id && g_grades[j].studentId==studentId){
                int maxM = g_exams[i].maxMarks>0?g_exams[i].maxMarks:100;
                if (g_grades[j].marks>= (maxM*40)/100) return 1;
            }
    }
    return 0;
}

void try_promote_waitlist(int courseId){
    int active = count_active_enrollments(courseId);
    int seats = g_courses[db_find_course_index(courseId)].capacity;
    if (active>=seats) return;
    int toFill = seats - active;
    for (int i=0;i<g_nEnrolls && toFill>0;i++)
        if (g_enrolls[i].courseId==courseId && g_enrolls[i].status==1){
            g_enrolls[i].status=0; toFill--;
            printf("\t[Waitlist → Active] Student %d in course %d\n", g_enrolls[i].studentId, courseId);
        }
}

void enroll_student(void){
    printf("Student ID: "); int sid=readInt(); if (db_find_student_index(sid)<0){ puts("No such student."); return; }
    printf("Course ID: ");  int cid=readInt(); int ci=db_find_course_index(cid); if (ci<0){ puts("No such course."); return; }
    if (enroll_is_enrolled(sid,cid)){ puts("Already enrolled or waitlisted."); return; }
    if (g_courses[ci].prereqCourseId!=-1 && !student_has_passed_course(sid, g_courses[ci].prereqCourseId)){
        puts("Prerequisite not met."); return;
    }
    Enrollment e; e.studentId=sid; e.courseId=cid; e.status=0;
    int active = count_active_enrollments(cid);
    if (active>=g_courses[ci].capacity){ e.status=1; puts("Course full → added to waitlist."); }
    else puts("Enrolled successfully.");
    g_enrolls[g_nEnrolls++]=e;
}

void drop_student(void){
    printf("Student ID: "); int sid=readInt();
    printf("Course ID: ");  int cid=readInt();
    for (int i=0;i<g_nEnrolls;i++)
        if (g_enrolls[i].studentId==sid && g_enrolls[i].courseId==cid && g_enrolls[i].status!=2){
            g_enrolls[i].status=2; puts("Dropped."); try_promote_waitlist(cid); return;
        }
    puts("Enrollment not found.");
}

void course_roster(void){
    printf("Course ID: "); int cid = readInt();
    int ci = db_find_course_index(cid);
    if (ci < 0){ puts(FG_RED "No such course." RESET); return; }

    ui_title("Course Roster");
    printf(BOLD "%s - %s" RESET "\n\n", g_courses[ci].code, g_courses[ci].title);
    ui_table_header("Student ID  Name", "Year", 40, 6);

    int found = 0;
    for (int i=0;i<g_nEnrolls;i++){
        if (g_enrolls[i].courseId==cid && g_enrolls[i].status==0){
            int si = db_find_student_index(g_enrolls[i].studentId);
            if (si>=0){
                char left[48], right[8];
                snprintf(left, sizeof left, "%-10d  %-24s", g_students[si].id, g_students[si].name);
                snprintf(right,sizeof right, "%d", g_students[si].year);
                ui_table_row_lr(left, right, 40, 6);
                found++;
            }
        }
    }
    if (!found) puts(DIM "No active enrollments." RESET);
}
