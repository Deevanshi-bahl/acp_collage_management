#include <stdio.h>
#include "db.h"
#include "ui.h"      // make sure this line is present
#include "analytics.h"

// keep your local counter or use the enrollments one
static int count_active_enrollments_local(int courseId){
    int c=0; 
    for(int i=0;i<g_nEnrolls;i++)
        if(g_enrolls[i].courseId==courseId && g_enrolls[i].status==0) c++;
    return c;
}

void analytics_run(void){
    ui_title("Analytics");                      // ✨ big banner

    puts(BOLD "Course Fill Rates:" RESET);
    for (int i=0;i<g_nCourses;i++){
        int active = count_active_enrollments_local(g_courses[i].id);
        int cap    = (g_courses[i].capacity > 0) ? g_courses[i].capacity : 1;
        int pct    = (active * 100) / cap;

        char left[64], right[64];
        snprintf(left,  sizeof left, " %s  %-24s", g_courses[i].code, g_courses[i].title);
        snprintf(right, sizeof right, "%3d/%-3d  (%d%%)", active, cap, pct);

        ui_progress_bar(28, pct, left, right);  // █ bar + labels
    }

    puts("\n" DIM "Tip: Aim for 70–85% fill; >90% indicates capacity pressure." RESET);
}
