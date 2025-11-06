// db.c — in-memory arrays + CSV persistence
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "db.h"

/* ==== SINGLE set of globals (definitions) ==== */
Student    g_students[MAX_STUDENTS];   int g_nStudents = 0;
Course     g_courses[MAX_COURSES];     int g_nCourses  = 0;
Enrollment g_enrolls[MAX_ENROLLS];     int g_nEnrolls  = 0;
Exam       g_exams[MAX_EXAMS];         int g_nExams    = 0;
Grade      g_grades[MAX_GRADES];       int g_nGrades   = 0;

int g_nextStudentId = 1001;
int g_nextCourseId  = 501;
int g_nextExamId    = 9001;

/* ==== helper finders ==== */
int db_find_student_index(int id){ for (int i=0;i<g_nStudents;i++) if (g_students[i].id==id) return i; return -1; }
int db_find_course_index (int id){ for (int i=0;i<g_nCourses;i++)  if (g_courses[i].id==id)  return i; return -1; }
int db_find_exam_index   (int id){ for (int i=0;i<g_nExams;i++)    if (g_exams[i].id==id)    return i; return -1; }

/* ==== CSV helpers ==== */
static void fpath(char *out, size_t n, const char *dir, const char *name){
    snprintf(out, n, "%s/%s", dir, name);
}

void db_save_all(const char *data_dir){
    char path[256]; FILE *f;

    // students
    fpath(path,sizeof path,data_dir,"students.csv");
    f=fopen(path,"w"); if (f){
        fprintf(f,"id,name,email,year\n");
        for(int i=0;i<g_nStudents;i++)
            fprintf(f,"%d,%s,%s,%d\n", g_students[i].id, g_students[i].name, g_students[i].email, g_students[i].year);
        fclose(f);
    }

    // courses
    fpath(path,sizeof path,data_dir,"courses.csv");
    f=fopen(path,"w"); if (f){
        fprintf(f,"id,code,title,credits,capacity,prereqId\n");
        for(int i=0;i<g_nCourses;i++)
            fprintf(f,"%d,%s,%s,%d,%d,%d\n", g_courses[i].id, g_courses[i].code, g_courses[i].title,
                    g_courses[i].credits, g_courses[i].capacity, g_courses[i].prereqCourseId);
        fclose(f);
    }

    // enrollments
    fpath(path,sizeof path,data_dir,"enrollments.csv");
    f=fopen(path,"w"); if (f){
        fprintf(f,"studentId,courseId,status\n");
        for(int i=0;i<g_nEnrolls;i++)
            fprintf(f,"%d,%d,%d\n", g_enrolls[i].studentId, g_enrolls[i].courseId, g_enrolls[i].status);
        fclose(f);
    }

    // exams
    fpath(path,sizeof path,data_dir,"exams.csv");
    f=fopen(path,"w"); if (f){
        fprintf(f,"id,courseId,y,m,d,slot,room,maxMarks\n");
        for(int i=0;i<g_nExams;i++){
            Exam e=g_exams[i];
            fprintf(f,"%d,%d,%d,%d,%d,%d,%s,%d\n",
                    e.id,e.courseId,e.when.y,e.when.m,e.when.d,e.when.slot,e.room,e.maxMarks);
        }
        fclose(f);
    }

    // grades
    fpath(path,sizeof path,data_dir,"grades.csv");
    f=fopen(path,"w"); if (f){
        fprintf(f,"examId,studentId,marks\n");
        for(int i=0;i<g_nGrades;i++)
            fprintf(f,"%d,%d,%d\n", g_grades[i].examId, g_grades[i].studentId, g_grades[i].marks);
        fclose(f);
    }

    printf("\n[Saved CSVs in %s]\n", data_dir);
}

void db_load_all(const char *data_dir){
    char path[256]; char line[512]; FILE *f;

    // students
    fpath(path,sizeof path,data_dir,"students.csv");
    f=fopen(path,"r"); if (f){
        fgets(line,sizeof line,f);
        while (fgets(line,sizeof line,f)){
            Student s; char name[STRLEN], email[STRLEN];
            if (sscanf(line, "%d,%63[^,],%63[^,],%d", &s.id, name, email, &s.year)==4){
                strncpy(s.name,name,STRLEN); strncpy(s.email,email,STRLEN);
                g_students[g_nStudents++]=s; if (s.id>=g_nextStudentId) g_nextStudentId=s.id+1;
            }
        }
        fclose(f);
    }

    // courses
    fpath(path,sizeof path,data_dir,"courses.csv");
    f=fopen(path,"r"); if (f){
        fgets(line,sizeof line,f);
        while (fgets(line,sizeof line,f)){
            Course c; char code[16], title[STRLEN];
            if (sscanf(line, "%d,%15[^,],%63[^,],%d,%d,%d", &c.id, code, title, &c.credits, &c.capacity, &c.prereqCourseId)==6){
                strncpy(c.code,code,16); strncpy(c.title,title,STRLEN);
                g_courses[g_nCourses++]=c; if (c.id>=g_nextCourseId) g_nextCourseId=c.id+1;
            }
        }
        fclose(f);
    }

    // enrollments
    fpath(path,sizeof path,data_dir,"enrollments.csv");
    f=fopen(path,"r"); if (f){
        fgets(line,sizeof line,f);
        while (fgets(line,sizeof line,f)){
            Enrollment e;
            if (sscanf(line, "%d,%d,%d", &e.studentId,&e.courseId,&e.status)==3)
                g_enrolls[g_nEnrolls++]=e;
        }
        fclose(f);
    }

    // exams
    fpath(path,sizeof path,data_dir,"exams.csv");
    f=fopen(path,"r"); if (f){
        fgets(line,sizeof line,f);
        while (fgets(line,sizeof line,f)){
            Exam e; char room[32];
            if (sscanf(line, "%d,%d,%d,%d,%d,%d,%31[^,],%d",
                       &e.id,&e.courseId,&e.when.y,&e.when.m,&e.when.d,&e.when.slot,room,&e.maxMarks)==8){
                strncpy(e.room,room,32);
                g_exams[g_nExams++]=e; if (e.id>=g_nextExamId) g_nextExamId=e.id+1;
            }
        }
        fclose(f);
    }

    // grades
    fpath(path,sizeof path,data_dir,"grades.csv");
    f=fopen(path,"r"); if (f){
        fgets(line,sizeof line,f);
        while (fgets(line,sizeof line,f)){
            Grade g;
            if (sscanf(line, "%d,%d,%d", &g.examId,&g.studentId,&g.marks)==3)
                g_grades[g_nGrades++]=g;
        }
        fclose(f);
    }
}

void db_seed_demo(void){
    if (g_nStudents || g_nCourses) return;
    Student a={g_nextStudentId++,"Aarav Shah","aarav@example.com",1};
    Student b={g_nextStudentId++,"Meera Nair","meera@example.com",2};
    Student c={g_nextStudentId++,"Kabir Rao","kabir@example.com",3};
    g_students[g_nStudents++]=a; g_students[g_nStudents++]=b; g_students[g_nStudents++]=c;

    Course c1={g_nextCourseId++,"CS101","Intro to C",4,2,-1};
    Course c2={g_nextCourseId++,"CS201","Data Structures",4,2,c1.id};
    g_courses[g_nCourses++]=c1; g_courses[g_nCourses++]=c2;
}
