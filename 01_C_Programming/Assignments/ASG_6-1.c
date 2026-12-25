#include <stdio.h>

#define NUM_STUDENTS 5

struct Student
{
    char name[30];
    int  age;
    int  degree;
    int  section;
};

void print(struct Student *arr)
{
    for (int i = 0; i < NUM_STUDENTS; i++)
    {
        printf("Student %d\n\n", i + 1);
        printf("Name    : %s\n",  arr[i].name);
        printf("Age     : %d\n",  arr[i].age);
        printf("Degree  : %d\n",  arr[i].degree);
        printf("Section : %d\n\n", arr[i].section);
    }
}

int main(void)
{
    struct Student students[NUM_STUDENTS] =
    {
        {"Nour",  15, 100, 2},
        {"Sara",   14, 92, 1},
        {"Moaz",   15, 75, 3},
        {"Mona",   16, 81, 2},
        {"Youssef",14, 95, 1}
    };

    print(students);   
    return 0;
}