/*
 * functions.h
 *
 *  Created on: 1 March 2024
 *      Author: Daisy Plunkett, William Lin
 */

#ifndef FUNCTIONS_H_
#define FUNCTIONS_H_
#include <stdbool.h>



//months enum
typedef enum
{
    JANUARY, FEBRUARY, MARCH, APRIL, MAY, JUNE, JULY, AUGUST, SEPTEMBER, OCTOBER, NOVEMBER, DECEMBER
} Months;


//structure of my type taskDescription
typedef struct{
    char taskName[20];
    int startMonth;
    int endMonth;
    int numDependencies;
    int dependencies[10];
} taskDescription;



void printLine (void);

void header (void);

void printGantt (taskDescription [], int);

void createGantt(void);

void userPrompts(taskDescription userTasks[], int numTasks);

void editTasks(taskDescription userTasks[], int numTasks);

void printDependentTasks(taskDescription taskList[], int taskId, int visitedTasks[]);

bool checkIfCircular(taskDescription userTasks[], int dependentTaskId, int resetVisitedTasks[]);

void asciiArt(void);

#endif /* FUNCTIONS_H_ */

