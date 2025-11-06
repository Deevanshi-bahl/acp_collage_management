#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "utils.h"

int readInt(void){
    int x;
    if (scanf("%d",&x)!=1){ while(getchar()!='\n'); return -1; }
    return x;
}

void readStr(char *buf, size_t n){
    int c; size_t i=0;
    while ((c=getchar())=='\n');
    if (c==EOF){ buf[0]='\0'; return; }
    buf[i++]=(char)c;
    for (; i<n-1; ++i){
        c=getchar(); if (c=='\n'||c==EOF) break; buf[i]=(char)c;
    }
    buf[i]='\0';
}

float gpa_from_marks(int marks){
    if (marks<0) return 0.0f;
    if (marks>=90) return 10.0f;
    if (marks>=80) return 9.0f;
    if (marks>=70) return 8.0f;
    if (marks>=60) return 7.0f;
    if (marks>=50) return 6.0f;
    if (marks>=40) return 5.0f;
    return 0.0f;
}
