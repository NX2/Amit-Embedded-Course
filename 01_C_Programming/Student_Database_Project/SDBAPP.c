#include <stdio.h>
#include "STD.h"
#include "SDB.h"
#include "SDBAPP.h"

/* super loop: shows the menu, takes the choice and calls SDB_action.
   it stops only when the user enters 0 */
void SDB_APP()
{
    uint32 choice;

    while (1)
    {
        printf("\n1. To add entry, enter 1\n");
        printf("2. To get used size in database, enter 2\n");
        printf("3. To read student data, enter 3\n");
        printf("4. To get the list of all student IDs, enter 4\n");
        printf("5. To check if ID exists, enter 5\n");
        printf("6. To delete student data, enter 6\n");
        printf("7. To check if database is full, enter 7\n");
        printf("0. To exit, enter 0\n");
        printf("Your choice: ");
        scanf("%u", &choice);

        if (choice == 0)
            break;

        SDB_action(choice);
    }
}

// takes the user choice and calls the function for it using switch 
void SDB_action(uint8 choice)
{
    uint32 id;
    uint32 list[SDB_MAX];
    uint8 count;
    uint8 i;

    switch (choice)
    {
    case 1:
        SDB_AddEntry();
        break;

    case 2:
        printf("Number of students: %u\n", SDB_GetUsedSize());
        break;

    case 3:
        printf("Enter student ID: ");
        scanf("%u", &id);
        SDB_ReadEntry(id);
        break;

    case 4:
        SDB_GetList(&count, list);
        printf("Number of students: %u\n", count);
        for (i = 0; i < count; i++)
        {
            printf("ID: %u\n", list[i]);
        }
        break;

    case 5:
        printf("Enter student ID: ");
        scanf("%u", &id);
        if (SDB_IsIdExist(id))
            printf("ID exists\n");
        else
            printf("ID not found\n");
        break;

    case 6:
        printf("Enter student ID: ");
        scanf("%u", &id);
        SDB_DeletEntry(id);
        break;

    case 7:
        if (SDB_IsFull())
            printf("Database is full\n");
        else
            printf("Database is not full\n");
        break;

    default:
        printf("Wrong choice, try again\n");
        break;
    }
}