#ifndef EXAMS_H
#define EXAMS_H
#include "db.h"
int  course_has_exam_clash(int courseId, ExamTime t);
void schedule_exam(void);
void list_exams(void);
#endif
