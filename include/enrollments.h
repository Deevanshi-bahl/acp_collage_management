#ifndef ENROLLMENTS_H
#define ENROLLMENTS_H
int  count_active_enrollments(int courseId);
int  enroll_is_enrolled(int studentId, int courseId);
int  student_has_passed_course(int studentId, int courseId);
void try_promote_waitlist(int courseId);
void enroll_student(void);
void drop_student(void);
void course_roster(void);
#endif
