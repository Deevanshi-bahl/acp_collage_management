#ifndef DB_H
#define DB_H

#define MAX_STUDENTS    500
#define MAX_COURSES     200
#define MAX_ENROLLS    2000
#define MAX_EXAMS       500
#define MAX_GRADES     3000
#define STRLEN           64

typedef struct { int y, m, d, slot; } ExamTime;  // slot 1..4

typedef struct {
    int id; char name[STRLEN]; char email[STRLEN]; int year;
} Student;

typedef struct {
    int id; char code[16]; char title[STRLEN]; int credits; int capacity; int prereqCourseId;
} Course;

// status: 0=active, 1=waitlisted, 2=dropped
typedef struct { int studentId; int courseId; int status; } Enrollment;

typedef struct { int id; int courseId; ExamTime when; char room[32]; int maxMarks; } Exam;
typedef struct { int examId; int studentId; int marks; } Grade;

/* globals defined in db.c */
extern Student    g_students[MAX_STUDENTS];   extern int g_nStudents;
extern Course     g_courses[MAX_COURSES];     extern int g_nCourses;
extern Enrollment g_enrolls[MAX_ENROLLS];     extern int g_nEnrolls;
extern Exam       g_exams[MAX_EXAMS];         extern int g_nExams;
extern Grade      g_grades[MAX_GRADES];       extern int g_nGrades;

extern int g_nextStudentId;
extern int g_nextCourseId;
extern int g_nextExamId;

/* db.c functions */
void db_save_all(const char *data_dir);
void db_load_all(const char *data_dir);
void db_seed_demo(void);

int db_find_student_index(int id);
int db_find_course_index(int id);
int db_find_exam_index(int id);

extern Student    g_students[MAX_STUDENTS];   extern int g_nStudents;
extern Course     g_courses[MAX_COURSES];     extern int g_nCourses;
extern Enrollment g_enrolls[MAX_ENROLLS];     extern int g_nEnrolls;
extern Exam       g_exams[MAX_EXAMS];         extern int g_nExams;
extern Grade      g_grades[MAX_GRADES];       extern int g_nGrades;

#endif
