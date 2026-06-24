#include<stdio.h>
#include<string.h>
#include"student.h"

void inputInformation(Student* stus, int N) {
	for (int i = 0; i < N; i++) {
		scanf("%s %s %f %f", stus->stu_number, stus->stu_name, stus->usual_mark, stus->exam_mark)
	}

}