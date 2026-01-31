/**
 * @file validateCLA.c
 * @brief Contains functions for validating command-line arguments
 *        and storing valid file names into a linked list (Slist).
 *
 * This module performs:
 * - Validation of file extensions (only `.txt`)
 * - Existence checks using fopen()
 * - Empty file detection using ftell()
 * - Duplicate checks before insertion
 */

#include "IS.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

/**
 * @brief Validates all command-line arguments and inserts valid `.txt` files
 *        into the file list.
 *
 * Validation performed:
 * - Must end with `.txt`
 * - File must exist
 * - File must not be empty
 * - File must not be a duplicate
 *
 * Invalid files are skipped with appropriate messages, but the function
 * continues processing the remaining arguments.
 *
 * @param argc Number of command-line arguments.
 * @param argv Array of argument strings.
 * @param head Pointer to head of file linked list (Slist).
 *
 * @return SUCCESS (1) always, because errors are handled per-file.
 */
int validateCLA(int argc, char *argv[], Slist **head)
{
    for(int i = 1; i < argc; i++)
    {
        /* Check for .txt extension */
        char *str = strstr(argv[i], ".txt");

        if(str == NULL)
        {
            printf("%s Invalid file.\nOnly .txt file is considered!!!\n",argv[i]);
            continue;
        }

        int length = strlen(argv[i]);

        /* Ensure .txt is at end of string */
        if(str != &argv[i][length - 4])
        {
            printf("%s Invalid file.\nOnly .txt file is considered!!!\n",argv[i]);
            continue;
        }

        /* Check if file exists */
        FILE *fp = fopen(argv[i], "r");
        if(fp == NULL)
        {
            printf(" %s File Not Found!!\n",argv[i]);
            continue;
        }

        /* Check for empty file */
        fseek(fp, 0, SEEK_END);
        if(ftell(fp) == 0)
        {
            printf("Empty File\n");
            fclose(fp);
            continue;
        }

        rewind(fp);
        fclose(fp);

        /* Insert into linked list */
        insertAtLast(head, argv[i]);
    }

    print(*head);
    return SUCCESS;
}

/**
 * @brief Inserts a file name into the end of the Slist.
 *
 * Handles:
 * - Duplicate detection using checkDuplicates()
 * - Dynamic allocation of new node
 *
 * @param head Pointer to head of the Slist.
 * @param str File name to insert.
 *
 * @return SUCCESS if inserted, FAILURE if duplicate or allocation failed.
 */
int insertAtLast(Slist **head, char *str)
{
    /* Check for duplicate files */
    if(checkDuplicates(*head, str) == SUCCESS)
    {
        printf("Same File\n");
        return FAILURE;
    }

    Slist *new = malloc(sizeof(Slist));
    if(new == NULL)
        return FAILURE;

    strcpy(new->str, str);
    new->link = NULL;

    /* If first node */
    if(*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }

    /* Traverse to last node */
    Slist *temp = *head;
    while(temp->link)
    {
        temp = temp->link;
    }

    temp->link = new;
    return SUCCESS;
}

/**
 * @brief Checks if a file already exists in the Slist.
 *
 * @param head Pointer to head of Slist.
 * @param str File name to check.
 *
 * @return SUCCESS if duplicate found, else FAILURE.
 */
int checkDuplicates(Slist *head, char *str)
{
    Slist *temp = head;

    while(temp)
    {
        if(strcmp(temp->str, str) == 0)
            return SUCCESS;

        temp = temp->link;
    }

    return FAILURE;
}

/**
 * @brief Prints the linked list of input files.
 *
 * Format example:
 * ```
 * Head : file1.txt -> file2.txt -> NULL
 * ```
 *
 * @param head Pointer to head of Slist.
 */
void print(Slist *head)
{
    printf("----------------------------------------\n");
    printf("Head : ");

    while(head->link != NULL)
    {
        printf("%s -> ", head->str);
        head = head->link;
    }

    printf("%s -> NULL\n", head->str);
    printf("----------------------------------------");
}