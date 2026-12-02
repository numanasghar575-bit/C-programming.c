#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct date {
    int year;
    int month;
    int day;
};

struct student {
    int number;
    char name[19];
    double grade;
    struct date *birthday;
    struct student *next;
};

struct student *create_student(int number, char *name, double grade, int year, int month, int day) {
    struct student *new_student = (struct student *)malloc(sizeof(struct student));
    new_student->number = number;
    strcpy(new_student->name, name);
    new_student->grade = grade;
    new_student->birthday = (struct date *)malloc(sizeof(struct date));
    new_student->birthday->year = year;
    new_student->birthday->month = month;
    new_student->birthday->day = day;
    new_student->next = NULL;
    return new_student;
}

int main() {
    struct student *first, *second, *third, *fourth, *head, *p;

    // Step 3: First 3 students - fixed
    first = create_student(202511111, "Park", 3.42, 2005, 3, 15);
    second = create_student(202522222, "Kim", 4.31, 2004, 11, 2);
    third = create_student(202633333, "Lee", 2.98, 2006, 7, 21);

    // Step 4: 4th student from input
    int number, year, month, day;
    char name[19];
    double grade;
    scanf("%d %s %lf", &number, name, &grade);
    scanf("%d %d %d", &year, &month, &day);
    fourth = create_student(number, name, grade, year, month, day);

    // Step 5: Link the cards
    head = first;
    first->next = second;
    second->next = third;
    third->next = fourth;
    fourth->next = NULL;

    // Step 6: Loop, print, total, best
    double total = 0;
    double best_grade = -1;
    char best_name[19] = "";

    int i = 1;
    for (p = head; p != NULL; p = p->next) {
        printf("Student %d: %d %s %.2f %04d-%02d-%02d\n",
               i, p->number, p->name, p->grade,
               p->birthday->year, p->birthday->month, p->birthday->day);
        total += p->grade;
        if (p->grade > best_grade) {
            best_grade = p->grade;
            strcpy(best_name, p->name);
        }
        i++;
    }

    // Step 7: Print total, average, best
    printf("Total: %.2f\n", total);
    printf("Average: %.2f\n", total / 4.0);
    printf("Best: %s\n", best_name);

    // Step 8: Free memory - birthday first, then student
    // Save next before free
    p = head;
    while (p != NULL) {
        struct student *next = p->next;
        free(p->birthday);
        free(p);
        p = next;
    }

    return 0;
}