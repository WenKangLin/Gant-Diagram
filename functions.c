/*
 * functions.c
 *
 *  Created on: 1 March 2024
 *      Author: Daisy Plunkett, William Lin
 */

#ifndef TESTFUNCTIONS_C_
#define TESTFUNCTIONS_C_



#endif /* FUNCTIONS_C_ */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "testfunctions.h"




//function to print line of "-"
void printLine (void)
{
    for (size_t i = 0; i <= 195; i++)
    {
        printf("-");
        fflush(stdout);
    }
    printf("\n");
    fflush(stdout);
}



//function to print out the months on the top of the gantt
void header (void)
{
const char monthName[12][20] = {"JANUARY", "FEBRUARY", "MARCH", "APRIL", "MAY", "JUNE", "JULY", "AUGUST", "SEPTEMBER", "OCTOBER", "NOVEMBER", "DECEMBER"};
int leftSpace = 0;
int rightSpace = 0;

    //space in top left corner
    printf("                    ");
    fflush(stdout);

    //whole top line
    for (size_t i = JANUARY; i <= DECEMBER; i++)
    {
        leftSpace = ((12 - strlen(monthName[i])) / 2);
        rightSpace = (12 - strlen(monthName[i]) - leftSpace);

        printf("|%*s%s%*s", leftSpace, "", monthName[i], rightSpace, "");
        fflush(stdout);
    }
    printf("| Dependencies \n");
    fflush(stdout);

    printLine();
}



void printGantt (taskDescription Tasks[], int numTasks)
{
	int rightSpace = 0;
	//goes through each task individually
	for (size_t i = 0; i < numTasks; i++)
	{
	    rightSpace = (20 - strlen(Tasks[i].taskName));

	    printf("%s%*s|", Tasks[i].taskName, rightSpace, "");
	    fflush(stdout);

	    // Print the Gantt chart for the current task
	    for (size_t j = JANUARY; j <= DECEMBER; j++)
	    {
	        if (j >= Tasks[i].startMonth && j <= Tasks[i].endMonth)
	        {
	            printf("    XXXX    |");
	            fflush(stdout);
	        }
	        else
	        {
	                printf("            |");
	                fflush(stdout);
	        }
	    }
	    // Print dependencies for the current task
	    for (size_t k = 0; k < Tasks[i].numDependencies; k++)
	    {
	        printf("%d ", Tasks[i].dependencies[k]);
	        fflush(stdout);
	    }
	        printf("\n");
	        fflush(stdout);

	        printLine();;
	}
}



void createGantt(void)
{
	// variable to store the number of tasks
    int numTasks;

    printf("How many tasks would you like to add? (1 - 10)\n");
    fflush(stdout);
    scanf("%d", &numTasks);

    // create an array to store the users entered tasks
    taskDescription userTasks[numTasks];

    // loop to create the tasks
    for(int i = 0; i < numTasks; i++)
    {
        printf("Please enter the task name:\n");
        fflush(stdout);
        scanf("%s", userTasks[i].taskName);

        printf("Start month (1 - 12):\n");
        fflush(stdout);
        scanf("%d", &userTasks[i].startMonth);

        printf("End month (1 - 12):\n");
        fflush(stdout);
        scanf("%d", &userTasks[i].endMonth);

        printf("Enter how many dependencies this task has:\n");
        fflush(stdout);
        scanf("%d", &userTasks[i].numDependencies);

        for (int j = 0; j < userTasks[i].numDependencies; j++)
        {
        	printf("Enter dependent task %d:\n", j + 1);
        	fflush(stdout);
        	scanf("%d", &userTasks[i].dependencies[j]);

     	}
    }
	header();
	printGantt(userTasks, numTasks);
	userPrompts(userTasks, numTasks);
}



void userPrompts(taskDescription userTasks[], int numTasks)
{
	// string to store the users input choice
	    char inputChoice[20];
	    // print statements to prompt the user to edit, test, or quit
	    printf("If you wish to edit the Gantt, type 'edit'.\n");
	    fflush(stdout);

	    printf("If you wish to run a test, type 'test'.\n");
	    fflush(stdout);

	    printf("If you wish to quit, type 'quit'.\n");
	    fflush(stdout);

	    printf("Press enter to confirm your choice.\n");
	    fflush(stdout);

	    // read the users input
	    scanf("%s", inputChoice);

	    // check if the user typed 'edit'
	    if (strcmp(inputChoice, "edit") == 0)
	    {
	    	editTasks(userTasks, numTasks);
	    }
	    else if (strcmp(inputChoice, "test") == 0)
	    {
	    		int visitedTasks[10] = {0};
	    		printDependentTasks(userTasks, numTasks, visitedTasks);

	    		printf("\n");
	    		fflush(stdout);
	    }
	    else if (strcmp(inputChoice, "quit") == 0)
	    {
			#ifdef _WIN32
	    		system("cls");
			#else
	    		system("clear");
			#endif
	    		exit(0);
	    }
}



// function to edit the tasks if the user types 'edit'
void editTasks(taskDescription userTasks[], int numTasks)
{
	char taskToEdit[20];

	printf("Please enter the task name you want to change\n");
	fflush(stdout);
	scanf("%s", taskToEdit);

	// create a variable to check the task index (which task to edit)
	int taskIndex = -1;
	for (int i = 0; i < numTasks; i++)
	{
		// check which task the user chose to edit
		if (strcmp(userTasks[i].taskName, taskToEdit) == 0)
		{
			taskIndex = i;
			break;
		}
	}

	// if the task index has been updated, meaning the task was a valid task to be edited, then continue on to edit it
	if (taskIndex != -1)
	{
		printf("Please enter a new name or rewrite the old name\n");
		fflush(stdout);
		scanf("%s", userTasks[taskIndex].taskName);

		printf("Start month (1 - 12):\n");
		fflush(stdout);
		scanf("%d", &userTasks[taskIndex].startMonth);

		printf("End month (1 - 12):\n");
		fflush(stdout);
		scanf("%d", &userTasks[taskIndex].endMonth);

		printf("Enter how many dependencies this task has:\n");
		fflush(stdout);
		scanf("%d", &userTasks[taskIndex].numDependencies);

		for (int j = 0; j < userTasks[taskIndex].numDependencies; j++)
		{
			printf("Enter dependent task %d:\n", j + 1);
			fflush(stdout);
			scanf("%d", &userTasks[taskIndex].dependencies[j]);
		}
	}
	else // if the task name entered was not a valid task, ask them to re-enter the task name until it is valid
	{
		do
		{
			printf("Task not found. Please re-enter the name:\n");
			fflush(stdout);
			scanf("%s", taskToEdit);


			for (int i = 0; i < numTasks; i++)
			{
				if (strcmp(userTasks[i].taskName, taskToEdit) == 0)
				{
					taskIndex = i;
					break;
				}
			}
		} while(taskIndex == -1);

		if (taskIndex != -1)
		{
			printf("Start month (1 - 12):\n");
			fflush(stdout);
			scanf("%d", &userTasks[taskIndex].startMonth);

			printf("End month (1 - 12):\n");
			fflush(stdout);
			scanf("%d", &userTasks[taskIndex].endMonth);

			printf("Enter how many dependencies this task has:\n");
			scanf("%d", &userTasks[taskIndex].numDependencies);

			for (int j = 0; j < userTasks[taskIndex].numDependencies; j++)
			{
				printf("Enter dependent task %d:\n", j + 1);
				scanf("%d", &userTasks[taskIndex].dependencies[j]);
			}
		}


	}
		 header();
		 printGantt(userTasks, numTasks); // print the updated gantt after user has edited it
		 userPrompts(userTasks, numTasks); // return to the user prompt function so the user can continue interacting with the gantt until they type 'quit'
}



bool checkIfCircular(taskDescription userTasks[], int dependentTaskId, int resetVisitedTasks[])
{
    // Mark the current task as visited
	resetVisitedTasks[dependentTaskId-1] = 1;

    for (int i = 0; i < userTasks[dependentTaskId-1].numDependencies; i++)
    {
        int TaskId = userTasks[dependentTaskId-1].dependencies[i];

        if (resetVisitedTasks[TaskId-1] == 1)
        {
            // If the dependent task is already visited, a circular dependency is found
            printf("*! Circular Dependency Found !*\n");
            fflush(stdout);

            return true;
        }
        // Recursively check for circular dependencies in the dependent tasks
        if (checkIfCircular(userTasks, TaskId, resetVisitedTasks))
        {
            return true;
        }
    }
    // Reset the visited flag for the current task before returning
    resetVisitedTasks[dependentTaskId-1] = 0;
    return false;
}



void printDependentTasks(taskDescription userTasks[], int numTasks, int visitedTasks[])
{
    printf("%d -> ", numTasks );
    fflush(stdout);
    //marks the tasks already visited
    visitedTasks[numTasks-1] = 1;

    //base case for this recursion is when we hit the first task which can't have a dependency because its the first task
    for (int i = 0; i < userTasks[numTasks-1].numDependencies; i++)
    {
        int dependentTaskId = userTasks[numTasks-1].dependencies[i];
        //if it is zero it means it hasn't been visited yet
        if (visitedTasks[dependentTaskId-1] == 0)
        {
            //it checks the dependency recursively
        	printDependentTasks(userTasks, dependentTaskId, visitedTasks);
        }
        else
        {
            //if it has been visited before it gives us a warning
        	printf("\n*! Warning - Potential Circular Dependency !*\n");
            fflush(stdout);
            //checks for a circular dependency
            int resetVisitedTasks[10] = {0};
            checkIfCircular(userTasks, dependentTaskId, resetVisitedTasks);
        }
    }
    // Check if a task has no dependencies, check the other tasks
    if (userTasks[numTasks-1].numDependencies == 0 && numTasks > 1)
    {
        // Calculate how many tasks to skip
        int skipCount = 2;
        int currentTask = numTasks - 1;
        while (currentTask > 1 && userTasks[currentTask-1].numDependencies == 0)
        {
            skipCount++;
            currentTask--;
        }
        // Skip tasks and continue with the previous one
        printDependentTasks(userTasks, numTasks - skipCount, visitedTasks);
    }
}



void asciiArt(void)
{
	char asciiArt[] = "                                ..@@@@.                          "
					  "                                ..=++=.                          "
					  "                                .@+++%.                          "
			          "                                .@+++@                           "
					  "                                .@+++@.                          "
				      "                                .=+++%                           "
					  "                               .==++=. .                         "
					  "                          .*@..@@+++%...@=.                      "
			          "                        .@......@@@%@@:....@.                    "
					  "                      .@........@++==........%                   "
					  "                     .@.........*++#..........@                  "
					  "                    .@..........=++@...........@                 "
				      "                    ...........@+++@...........+.                "
					  "                    @..........@+++@............#                "
					  "                   .=....-=#@@@@@@@@@@@@@#+-:...:.               "
					  "                    @#@@@@@@@@@@@*++##@@@@@@@@@*@                "
					  "                    -:::::::::::::::::::::::::::@                "
			          "                    .=::::::::::::::::::::::::::.                "
					  "                    .%:::::::::::::::::::::::::%.                "
				 	  "                    .@:::::::::::::::::::::::::@.                "
					  "                    .@:::::::::::::::::::::::::*.                "
					  "                     +::::@@=::::::::::::@@+::.-.                "
					  "                     .*::#@@%:::::::::::=@@@::=..                "
			          "                     .@:++:::::::@:#-::::::++:@.                 "
					  "                     .@:::::::::::::::::::::::@                  "
					  "                      .:::::::::::::::::::::::#                  "
					  "                      .*:::::::::::::::::::::=.                  "
					  "                       @:::::-=::::::@@#:::::@.                  "
					  "                       @::::-@@@:#@::@@*%@@::@.                  "
					  "                       =.#@@::.::@@#::@-.@:::@                   "
					  "                       .=:-::@@@:::::@@@:#@@..                   "
					  "                       .@=@@-::+::@@*:@=::@:@.                   "
					  "                       .@:::::@@@::::@@@:::.@.                   "
					  "                       ..@.@@@@+-:-=#@@@@..@.                    "
					  "                          . %@@@%#**#%@@@:.                      ";

	printf("%s", asciiArt);
	fflush(stdout);
}
