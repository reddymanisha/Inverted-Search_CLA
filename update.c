/**
 * @file update.c
 * @brief Handles loading an existing database file and updating the hash table with new entries.
 *
 * This file implements:
 *  - Validation and loading of a saved database (.txt)
 *  - Parsing and reconstructing the hash table from the file
 *  - Matching and removing duplicate files from the Slist
 *  - Creating database entries for newly added files
 *
 * The update process ensures old data is reloaded and new files are appended appropriately.
 */

#include "IS.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/**
 * @brief Removes leading and trailing spaces from a string.
 *
 * @param str Input string to trim.
 * @return Pointer to the trimmed string (modified in-place).
 */
char *trim(char *str)
{
    while (isspace(*str)) str++; 
    if (*str == 0) return str;

    char *end = str + strlen(str) - 1;
    while (end > str && isspace(*end)) end--;
    *(end + 1) = '\0';

    return str;
}

/**
 * @brief Checks if a file already exists anywhere in the hash table.
 *
 * Searches through all mainNodes and subNodes to verify
 * whether the given file is already part of the indexed database.
 *
 * @param hTable Pointer to the hash table.
 * @param fileName Filename to search for.
 * @return 1 if exists, otherwise 0.
 */
int fileExistsInHash(hash_t **hTable, char *fileName)
{
    for (int i = 0; i < 27; i++)
    {
        mainNode_t *m = hTable[i]->hNext;
        while (m)
        {
            subNode_t *s = m->subLink;
            while (s)
            {
                if (strcmp(s->fileName, fileName) == 0)
                    return 1;
                s = s->sNext;
            }
            m = m->mNext;
        }
    }
    return 0;
}

/**
 * @brief Deletes a filename from the Slist.
 *
 * Used during database update to remove files that are already
 * present in the database file.
 *
 * @param head Pointer to the Slist head.
 * @param fileName Name of the file to delete.
 */
void deleteFileFromSlist(Slist **head, char *fileName)
{
    Slist *temp = *head, *prev = NULL;
    while (temp)
    {
        if (strcmp(temp->str, fileName) == 0)
        {
            if (prev == NULL)
                *head = temp->link;
            else
                prev->link = temp->link;

            free(temp);
            return;
        }
        prev = temp;
        temp = temp->link;
    }
}

/**
 * @brief Updates the hash table by loading existing database data and adding new files.
 *
 * ### What this function does:
 * 1. Prompts for a database file (must end with `.txt`)
 * 2. Loads and parses each entry stored in the database
 * 3. Reconstructs mainNode and subNode structures
 * 4. Inserts them back into the hash table
 * 5. Compares Slist files against loaded data
 * 6. Deletes duplicates from Slist
 * 7. If any new files remain → calls `createDataBase()` to index them
 *
 * ### Database file format (example):
 * @code
 * #|  0   | apple        |    2     | file1.txt |    3    |#
 * #|      |              |          | file2.txt |    1    |#
 * @endcode
 *
 * @param head Pointer to the Slist containing file names.
 * @param mNode Unused pointer to mainNode (kept for compatibility).
 * @param sNode Unused pointer to subNode (kept for compatibility).
 * @param hTable Hash table to store loaded database into.
 *
 * @return SUCCESS when update is complete, FAILURE on error.
 */
int updateDataBase(Slist **head, mainNode_t **mNode, subNode_t **sNode, hash_t **hTable)
{
    char dataBaseFile[50];
    printf("Enter the database file : ");
    scanf("%s", dataBaseFile);

    char *str = strstr(dataBaseFile, ".txt");
    if (str == NULL || str != &dataBaseFile[strlen(dataBaseFile) - 4])
    {
        printf("ERROR: Invalid file. Only '.txt' files are allowed.\n");
        return FAILURE;
    }

    FILE *fp = fopen(dataBaseFile, "r");
    if (fp == NULL)
    {
        printf("ERROR: Unable to open the database file!\n");
        return FAILURE;
    }

    char line[512];

    /* ------------------ READ DB FILE AND LOAD INTO HASH TABLE ------------------ */
    while (fgets(line, sizeof(line), fp))
    {
        if (line[0] != '#')
            continue;

        char *arr[6];
        int i = 0;
        char *token = strtok(line, "|");
        while (token && i < 6)
        {
            arr[i++] = trim(token);
            token = strtok(NULL, "|");
        }

        if (i < 6) continue;

        int index     = atoi(arr[1]);
        char *word    = trim(arr[2]);
        int fileCount = atoi(arr[3]);
        char *fName1  = trim(arr[4]);
        int wc1       = atoi(arr[5]);

        if (strlen(word) == 0 || strlen(fName1) == 0)
            continue;

        mainNode_t *newMain = malloc(sizeof(mainNode_t));
        strcpy(newMain->word, word);
        newMain->fileCount = fileCount;
        newMain->mNext = NULL;
        newMain->subLink = NULL;

        subNode_t *firstS = malloc(sizeof(subNode_t));
        strcpy(firstS->fileName, fName1);
        firstS->wordCount = wc1;
        firstS->sNext = NULL;
        newMain->subLink = firstS;

        for (int j = 1; j < fileCount; j++)
        {
            if (!fgets(line, sizeof(line), fp))
                break;

            char *arrSub[6];
            int k = 0;
            char *t = strtok(line, "|");
            while (t && k < 6)
            {
                arrSub[k++] = trim(t);
                t = strtok(NULL, "|");
            }

            if (k < 6) continue;

            char *fnX = trim(arrSub[4]);
            int wcX   = atoi(arrSub[5]);

            if (strlen(fnX) == 0)
                continue;

            subNode_t *newSub = malloc(sizeof(subNode_t));
            strcpy(newSub->fileName, fnX);
            newSub->wordCount = wcX;
            newSub->sNext = NULL;

            subNode_t *tempS = newMain->subLink;
            while (tempS->sNext != NULL)
                tempS = tempS->sNext;

            tempS->sNext = newSub;
        }

        if (hTable[index]->hNext == NULL)
            hTable[index]->hNext = newMain;
        else
        {
            mainNode_t *t = hTable[index]->hNext;
            while (t->mNext != NULL)
                t = t->mNext;
            t->mNext = newMain;
        }
    }

    fclose(fp);

    /* ------------------ DELETE FILES THAT ALREADY EXIST IN DB ------------------ */
    Slist *temp = *head;
    while (temp)
    {
        if (fileExistsInHash(hTable, temp->str))
        {
            deleteFileFromSlist(head, temp->str);
        }
        temp = temp->link;
    }

    /* ------------------ REMAINING FILES ARE NEW → CREATE DB ------------------ */
    if (*head != NULL)
    {
        printf("INFO: New files found → updating database...\n");
        createDataBase(head, mNode, sNode, hTable);
    }
    else
    {
        printf("INFO: No new files found. Database is up-to-date.\n");
    }

    return SUCCESS;
}