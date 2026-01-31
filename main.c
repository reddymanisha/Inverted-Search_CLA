/**
 * @file main.c
 * @brief Driver program for the Inverted Search Engine.
 *
 * This file handles:
 * - Command-line argument validation
 * - Creation of file list (Slist)
 * - Initialization of hash table
 * - Menu-driven operations:
 *      1. Create Database
 *      2. Display Database
 *      3. Search
 *      4. Update Database
 *      5. Save Database
 *      6. Exit
 *
 * The program uses a hash table of 27 buckets (A–Z + others)
 * and builds the inverted index by linking mainNodes (words)
 * and subNodes (file and word counts).
 */

#include "IS.h"
#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Entry point of the Inverted Search program.
 *
 * This function performs:
 * - Input validation for `.txt` files
 * - Dynamic creation of hash table
 * - Interactive menu for all major operations:
 *      - createDataBase()
 *      - displayHashTable()
 *      - searchWord()
 *      - updateDataBase()
 *      - saveDataBase()
 *
 * The program prevents:
 * - Creating database multiple times
 * - Updating before creation
 * - Searching or saving when DB is empty
 *
 * @param argc Number of command-line arguments.
 * @param argv Array of command-line argument strings.
 *
 * @return int (0 on normal exit, non-zero on initialization errors)
 */
int main(int argc, char *argv[])
{
    /* ---------------------------------------------------------------------- */
    /*                  Command-Line Argument Validation                       */
    /* ---------------------------------------------------------------------- */

    if(argc <= 1)
    {
        printf("ERROR: No '.txt' file provided!!!\n");
        return 0;
    }

    Slist *head = NULL;

    if(validateCLA(argc, argv, &head) != SUCCESS)
    {
        printf("ERROR: Unable to store command line arguments!!!\n");
        return 0;
    }

    /* ---------------------------------------------------------------------- */
    /*                      Hash Table Initialization                          */
    /* ---------------------------------------------------------------------- */

    mainNode_t *mNode = NULL;
    subNode_t *sNode = NULL;

    hash_t *hTable[27];

    for(int i = 0; i < 27; i++)
    {
        hTable[i] = malloc(sizeof(hash_t));
        hTable[i]->hNext = NULL;
    }

    /* Flags for controlling create/update restrictions */
    int dbCreated = 0;  /**< Prevents multiple creation operations */
    int dbUpdated = 0;  /**< Prevents multiple update operations */

    /* ---------------------------------------------------------------------- */
    /*                            Menu Loop                                   */
    /* ---------------------------------------------------------------------- */

    while(1)
    {
        printf("\nOperations\n");
        printf("----------------------------------------\n");
        printf("1. Create Database \n2. Display Database \n3. Search \n4. Update \n5. Save\n6. Exit\n");
        printf("----------------------------------------\n");

        int choice;
        printf("Enter your Choice : ");
        scanf("%d", &choice);

        /* -------------------------------------------------------------- */
        /*                         Menu Handling                          */
        /* -------------------------------------------------------------- */

        switch(choice)
        {
            case 1: // Create Database
                if(dbCreated)
                {
                    printf("ERROR: Database already created. Cannot create again!!!\n");
                }
                else
                {
                    if(createDataBase(&head, &mNode, &sNode, hTable) == SUCCESS)
                    {
                        printf("INFO: Database created successfully!!!\n");
                        dbCreated = 1;
                    }
                    else
                    {
                        printf("ERROR: Unable to create database!!!\n");
                    }
                }
                break;

            case 2: // Display Database
                if(!dbCreated && !dbUpdated)
                {
                    printf("INFO: Database is empty. Nothing to display!!!\n");
                }
                else
                {
                    displayHashTable(hTable);
                }
                break;

            case 3: // Search Operation
                if(!dbCreated && !dbUpdated)
                {
                    printf("INFO: Database is empty. Cannot search!!!\n");
                }
                else
                {
                    searchWord(hTable);
                }
                break;

            case 4: // Update Database
                if((!dbUpdated && dbCreated) || dbUpdated)
                {
                    printf("ERROR: Database already updated. Cannot update again!!!\n");
                }
                else
                {
                    if(updateDataBase(&head, &mNode, &sNode, hTable) == SUCCESS)
                    {
                        printf("INFO: Database updated successfully!!!\n");
                        dbUpdated = 1;
                    }
                    else
                    {
                        printf("ERROR: Unable to update database!!!\n");
                    }
                }
                break;

            case 5: // Save Database to file
                if(!dbCreated && !dbUpdated)
                {
                    printf("ERROR: Database is empty. Cannot save!!!\n");
                }
                else
                {
                    if(saveDataBase(hTable, &head) == SUCCESS)
                    {
                        printf("INFO: Database saved successfully!!!\n");
                    }
                    else
                    {
                        printf("ERROR: Unable to save database!!!\n");
                    }
                }
                break;

            case 6: // Exit Program
                printf("Exiting program...\n");
                exit(0);

            default:
                printf("ERROR: Invalid input. Please try again!!!\n");
        }
    }

    return 0;
}