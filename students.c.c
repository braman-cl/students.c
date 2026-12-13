#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char name[64];
    int birth_year;
    int course;
    double avg_grade;
} Student;

/* Сравнение строк без учёта регистра (безопасно для любого компилятора) */
int str_casecmp_custom(const char *s1, const char *s2) {
    while (*s1 && *s2) {
        unsigned char c1 = (unsigned char)tolower((unsigned char)*s1);
        unsigned char c2 = (unsigned char)tolower((unsigned char)*s2);
        if (c1 != c2) {
            return (int)c1 - (int)c2;
        }
        s1++;
        s2++;
    }
    return (int)(unsigned char)tolower((unsigned char)*s1) -
           (int)(unsigned char)tolower((unsigned char)*s2);
}

void print_student(const Student *st) {
    printf("%-36s | %4d | %1d | %.2f\n",
           st->name, st->birth_year, st->course, st->avg_grade);
}

void print_students(const Student arr[], int size, const char *title) {
    printf("\n=== %s ===\n", title);
    printf("%-36s | %-4s | %-1s | %-5s\n", "Name", "Year", "C", "Grade");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < size; i++) {
        print_student(&arr[i]);
    }
}

/* --- Компараторы по имени --- */
int cmp_name_asc(const void *a, const void *b) {
    const Student *s1 = (const Student *)a;
    const Student *s2 = (const Student *)b;
    return str_casecmp_custom(s1->name, s2->name);
}

int cmp_name_desc(const void *a, const void *b) {
    return -cmp_name_asc(a, b);
}

/* --- Компараторы по году рождения --- */
int cmp_year_asc(const void *a, const void *b) {
    const Student *s1 = (const Student *)a;
    const Student *s2 = (const Student *)b;
    if (s1->birth_year != s2->birth_year) {
        return (s1->birth_year > s2->birth_year) ? 1 : -1;
    }
    return str_casecmp_custom(s1->name, s2->name);
}

int cmp_year_desc(const void *a, const void *b) {
    return -cmp_year_asc(a, b);
}

/* --- Компараторы по курсу --- */
int cmp_course_asc(const void *a, const void *b) {
    const Student *s1 = (const Student *)a;
    const Student *s2 = (const Student *)b;
    if (s1->course != s2->course) {
        return (s1->course > s2->course) ? 1 : -1;
    }
    return str_casecmp_custom(s1->name, s2->name);
}

int cmp_course_desc(const void *a, const void *b) {
    return -cmp_course_asc(a, b);
}

/* --- Компараторы по среднему баллу --- */
int cmp_grade_asc(const void *a, const void *b) {
    const Student *s1 = (const Student *)a;
    const Student *s2 = (const Student *)b;
    if (s1->avg_grade < s2->avg_grade) return -1;
    if (s1->avg_grade > s2->avg_grade) return 1;
    return str_casecmp_custom(s1->name, s2->name);
}

int cmp_grade_desc(const void *a, const void *b) {
    return -cmp_grade_asc(a, b);
}

int main(void) {
    Student group[] = {
        {"Ilnitskyi Danylo Oleksandrovych", 2008, 1, 84.5},
        {"Iliashenko Serhii Vitaliiovych", 2008, 1, 79.0},
        {"Baranets Yurii Romanovych", 2007, 1, 91.2},
        {"Berezhnytska Daniila Oleksandrivna", 2008, 1, 95.0},
        {"Braman Maksym Serhiiovych", 2009, 1, 88.4},
        {"Burkov Artur Serhiiovych", 2008, 1, 74.8},
        {"Vertehel Mykola Oleksandrovych", 2008, 1, 81.0},
        {"Vysotiuk Artur Viktorovych", 2007, 1, 86.7},
        {"Holivets Oleksandr Vitaliiovych", 2008, 1, 77.5},
        {"Dudnichenko Oleksii Oleksandrovych", 2008, 1, 89.3}
    };

    int n = (int)(sizeof(group) / sizeof(group[0]));
    Student sorted[128];

    /* 1. По имени: по возрастанию и по убыванию */
    memcpy(sorted, group, sizeof(group));
    qsort(sorted, n, sizeof(Student), cmp_name_asc);
    print_students(sorted, n, "Sort by NAME (ascending)");

    memcpy(sorted, group, sizeof(group));
    qsort(sorted, n, sizeof(Student), cmp_name_desc);
    print_students(sorted, n, "Sort by NAME (descending)");

    /* 2. По году рождения: по возрастанию и по убыванию */
    memcpy(sorted, group, sizeof(group));
    qsort(sorted, n, sizeof(Student), cmp_year_asc);
    print_students(sorted, n, "Sort by BIRTH YEAR (ascending)");

    memcpy(sorted, group, sizeof(group));
    qsort(sorted, n, sizeof(Student), cmp_year_desc);
    print_students(sorted, n, "Sort by BIRTH YEAR (descending)");

    /* 3. По курсу: по возрастанию и по убыванию */
    memcpy(sorted, group, sizeof(group));
    qsort(sorted, n, sizeof(Student), cmp_course_asc);
    print_students(sorted, n, "Sort by COURSE (ascending)");

    memcpy(sorted, group, sizeof(group));
    qsort(sorted, n, sizeof(Student), cmp_course_desc);
    print_students(sorted, n, "Sort by COURSE (descending)");

    /* 4. По среднему баллу: по возрастанию и по убыванию */
    memcpy(sorted, group, sizeof(group));
    qsort(sorted, n, sizeof(Student), cmp_grade_asc);
    print_students(sorted, n, "Sort by AVERAGE GRADE (ascending)");

    memcpy(sorted, group, sizeof(group));
    qsort(sorted, n, sizeof(Student), cmp_grade_desc);
    print_students(sorted, n, "Sort by AVERAGE GRADE (descending)");

    return 0;
}