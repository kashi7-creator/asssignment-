
#include <stdio.h>
#include <string.h>

#define MAX 50
#define RATINGS 5

// Function to read a string
void readString(char str[], int size)
{
    if (fgets(str, size, stdin) != NULL)
    {
        str[strcspn(str, "\n")] = '\0';
    }
}

// Function to read an integer
int readInteger()
{
    char line[100];
    int n;

    while (1)
    {
        if (fgets(line, sizeof(line), stdin) == NULL)
            return 0;

        if (sscanf(line, "%d", &n) == 1)
            return n;

        printf("Invalid input. Enter a number: ");
    }
}

// Function to add feedback
void addFeedback(int sno[], char course[][50],
                 int ratings[][RATINGS],
                 float average[], int *count)
{
    int i, sum = 0;

    if (*count >= MAX)
    {
        printf("Feedback storage is full!\n");
        return;
    }

    printf("Enter course name: ");
    readString(course[*count], 50);

    if (strlen(course[*count]) == 0)
    {
        printf("Course name cannot be empty!\n");
        return;
    }

    for (i = 0; i < RATINGS; i++)
    {
        printf("Enter Rating %d (1-5): ", i + 1);

        ratings[*count][i] = readInteger();

        while (ratings[*count][i] < 1 ||
               ratings[*count][i] > 5)
        {
            printf("Enter a rating between 1 and 5: ");
            ratings[*count][i] = readInteger();
        }

        sum = sum + ratings[*count][i];
    }

    sno[*count] = *count + 1;

    average[*count] = (float)sum / RATINGS;

    (*count)++;

    printf("\nFeedback added successfully!\n");
    printf("Serial Number: %d\n", sno[*count - 1]);
    printf("Average Rating: %.2f\n", average[*count - 1]);
}

// Function to view all feedback
void viewFeedback(int sno[], char course[][50],
                  int ratings[][RATINGS],
                  float average[], int count)
{
    int i, j;

    if (count == 0)
    {
        printf("No feedback available.\n");
        return;
    }

    printf("\n========== ALL FEEDBACK ==========\n");

    for (i = 0; i < count; i++)
    {
        printf("\nS.No.: %d\n", sno[i]);
        printf("Course: %s\n", course[i]);

        for (j = 0; j < RATINGS; j++)
        {
            printf("Rating %d: %d\n",
                   j + 1, ratings[i][j]);
        }

        printf("Average Rating: %.2f\n", average[i]);
        printf("----------------------------------\n");
    }
}

// Function to search feedback by course
void searchFeedback(int sno[], char course[][50],
                    int ratings[][RATINGS],
                    float average[], int count)
{
    char search[50];
    int i, j, found = 0;

    printf("Enter course name to search: ");
    readString(search, 50);

    for (i = 0; i < count; i++)
    {
        if (strcmp(course[i], search) == 0)
        {
            printf("\nFeedback Found!\n");
            printf("S.No.: %d\n", sno[i]);
            printf("Course: %s\n", course[i]);

            for (j = 0; j < RATINGS; j++)
            {
                printf("Rating %d: %d\n",
                       j + 1, ratings[i][j]);
            }

            printf("Average Rating: %.2f\n", average[i]);

            found = 1;
        }
    }

    if (found == 0)
    {
        printf("No feedback found for this course.\n");
    }
}

// Main function
int main()
{
    int sno[MAX];
    int ratings[MAX][RATINGS];
    char course[MAX][50];
    float average[MAX];

    int count = 0;
    int choice;

    do
    {
        printf("\n================================\n");
        printf("      COURSE FEEDBACK COLLECTOR\n");
        printf("================================\n");
        printf("1. Add Feedback\n");
        printf("2. View All Feedback\n");
        printf("3. Search Feedback by Course\n");
        printf("4. Exit\n");
        printf("================================\n");

        printf("Enter your choice: ");
        choice = readInteger();

        switch (choice)
        {
            case 1:
                addFeedback(sno, course, ratings,
                            average, &count);
                break;

            case 2:
                viewFeedback(sno, course, ratings,
                             average, count);
                break;

            case 3:
                searchFeedback(sno, course, ratings,
                               average, count);
                break;

            case 4:
                printf("Exiting the program. Thank you!\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }

    } while (choice != 4);

    return 0;
}
