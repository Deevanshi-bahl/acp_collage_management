#include <stdio.h>
#include <sys/stat.h>
#ifdef _WIN32
  #include <direct.h>
  #define MKDIR(path) _mkdir(path)
#else
  #define MKDIR(path) mkdir(path, 0775)
#endif

#include "db.h"
#include "utils.h"
#include "students.h"
#include "courses.h"
#include "enrollments.h"
#include "exams.h"
#include "grades.h"
#include "analytics.h"
#include "ui.h" 

static void menu(){
    puts("\n=== College Management ===");
    puts("1. Add student");
    puts("2. List students");
    puts("3. Add course");
    puts("4. List courses");
    puts("5. Enroll student");
    puts("6. Drop student");
    puts("7. Show course roster");
    puts("8. Schedule exam");
    puts("9. List exams");
    puts("10. Record/Update grade");
    puts("11. Student transcript");
    puts("12. Analytics");
    puts("13. Save to CSV");
    puts("0. Exit (auto-save)");
    printf("Select: ");
}

int main(void){
  ui_enable_ansi();  // enables color & UTF-8 on Windows
  ui_title("COLLEGE MANAGEMENT SYSTEM");
    const char *DATA_DIR = "data";
    MKDIR(DATA_DIR);
    db_load_all(DATA_DIR);
    db_seed_demo();

    for(;;){
        menu();
        int ch = readInt();
        switch(ch){
            case 1:  student_add(); break;
            case 2:  student_list(); break;
            case 3:  course_add(); break;
            case 4:  course_list(); break;
            case 5:  enroll_student(); break;
            case 6:  drop_student(); break;
            case 7:  course_roster(); break;
            case 8:  schedule_exam(); break;
            case 9:  list_exams(); break;
            case 10: record_grade(); break;
            case 11: print_transcript(); break;
            case 12: analytics_run(); break;
            case 13: db_save_all(DATA_DIR); break;
            case 0:  db_save_all(DATA_DIR); puts("Goodbye!"); return 0;
            default: puts("Invalid option.");
        }
    }
}
