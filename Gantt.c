/*
 * Gantt.c
 *
 *  Created on: 1 March 2024
 *      Author: Daisy Plunkett, William Lin
 */
#include <stdio.h>
#include <string.h>
#include "functions.h"



int main(void){

    //introduction text to the user
    int choice;
    printf("Welcome to the Gantt Generator\n");
    fflush(stdout);

    printf("Would you like to use the test example or create your own Gantt?\n");
    fflush(stdout);

    printf("Press: (1) to use the test example   or   (2) to create your own Gantt\n");
    fflush(stdout);
    scanf("%d", &choice);

    while (choice != 1 && choice != 2)
    {
    	printf("Press: (1) to use the test example   or   (2) to create your own Gantt\n");
        fflush(stdout);
        scanf("%d", &choice);
    }
    //code to display a gantt
    switch  (choice)
    {
        //if they chose to use test example
        case 1:
        	header();
        	//hardcoding the test example tasks
        	taskDescription Tasks[10] = {
            {"Shower", 1, 1, 0, {}},
       	    {"Dress", 2, 2, 1, {1}},
       	    {"Breakfast", 3, 3, 1, {8}},
       	    {"Commute", 4, 4, 1, {3}},
       	    {"Class", 5, 5, 1, {4}},
       	    {"Socialise", 6, 8, 1, {5}},
       	    {"Lunch", 9, 9, 1, {6}},
       	    {"Dinner", 10, 10, 1, {7}},
       	    {"Study", 11, 11, 1, {8}},
            {"GoHome", 12, 12, 1, {9}}
       	    };
        	printGantt(Tasks, 10);
        	userPrompts(Tasks, 10);
            break;
        //if they chose to create their own Gantt
        case 2:
        	createGantt();
            break;
    }
    return 0;
}
