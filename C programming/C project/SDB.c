#include <stdio.h>
#include "STD.h"
#include "SDB.h"

/* the database: an array of students and a counter for how many are stored
and they are static so only the functions in this file can use them */
static student database[SDB_MAX];
static uint8 size = 0;

/* checks if the database is full
I compare the counter with the max size, no need to loop */
BOOL SDB_IsFull()
{
    if (size == SDB_MAX)
        return TRUE;
    else
        return FALSE;
}

// returns how many students are stored (the counter) 
uint8 SDB_GetUsedSize()
{
    return size;
}

//checks if an id is in the database by looping on all stored students 
BOOL SDB_IsIdExist(uint32 id)
{
    uint8 i;
    for (i = 0; i < size; i++)
    {
        if (database[i].Student_ID == id)
            return TRUE;
    }
    return FALSE;
}

/* asks the user for the student data and adds it
   I read into a temporary student first, so if the data is wrong
   nothing is added to the database
   returns 1 if added, 0 if not */
BOOL SDB_AddEntry()
{
    student s;

    if (SDB_IsFull())
    {
        printf("Database is full\n");
        return FALSE;
    }

    printf("Enter student ID: ");
    scanf("%u", &s.Student_ID);
    if (SDB_IsIdExist(s.Student_ID))
    {
        printf("This ID already exists\n");
        return FALSE;
    }

    printf("Enter student year (1-4): ");
    scanf("%u", &s.Student_year);
    if (s.Student_year < 1 || s.Student_year > 4)
    {
        printf("Wrong year\n");
        return FALSE;
    }

    printf("Enter Course1 ID: ");
    scanf("%u", &s.Course1_ID);
    printf("Enter Course1 grade (0-100): ");
    scanf("%u", &s.Course1_grade);

    printf("Enter Course2 ID: ");
    scanf("%u", &s.Course2_ID);
    printf("Enter Course2 grade (0-100): ");
    scanf("%u", &s.Course2_grade);

    printf("Enter Course3 ID: ");
    scanf("%u", &s.Course3_ID);
    printf("Enter Course3 grade (0-100): ");
    scanf("%u", &s.Course3_grade);

    if (s.Course1_grade > 100 || s.Course2_grade > 100 || s.Course3_grade > 100)
    {
        printf("Wrong grade, it must be from 0 to 100\n");
        return FALSE;
    }

    database[size] = s;
    size++;
    printf("Student added successfully\n");
    return TRUE;
}

/* deletes the student with the given id
   after finding him I move every student after him one place back
   so there is no empty place in the middle of the array */
void SDB_DeletEntry(uint32 id)
{
    uint8 i, j;

    for (i = 0; i < size; i++)
    {
        if (database[i].Student_ID == id)
        {
            for (j = i; j < size - 1; j++)
            {
                database[j] = database[j + 1];
            }
            size--;
            printf("Student deleted\n");
            return;
        }
    }
    printf("This ID is not found\n");
}

/* prints the data of the student with the given id
   returns 1 if found, 0 if not */
BOOL SDB_ReadEntry(uint32 id)
{
    uint8 i;

    for (i = 0; i < size; i++)
    {
        if (database[i].Student_ID == id)
        {
            printf("Student ID: %u\n", database[i].Student_ID);
            printf("Student year: %u\n", database[i].Student_year);
            printf("Course1 ID: %u, grade: %u\n", database[i].Course1_ID, database[i].Course1_grade);
            printf("Course2 ID: %u, grade: %u\n", database[i].Course2_ID, database[i].Course2_grade);
            printf("Course3 ID: %u, grade: %u\n", database[i].Course3_ID, database[i].Course3_grade);
            return TRUE;
        }
    }
    printf("This ID is not found\n");
    return FALSE;
}

/* gives the number of students in *count and all the ids in the list array
   I use pointers because a function can't return two things
   so it writes the results in the caller's variables */
void SDB_GetList(uint8 *count, uint32 *list)
{
    uint8 i;

    *count = size;
    for (i = 0; i < size; i++)
    {
        list[i] = database[i].Student_ID;
    }
}