/**
 * @file save.c
 * @brief Contains the function to save the current inverted index database into a text file.
 *
 * This file implements the logic to:
 *  - Validate user-provided database filename
 *  - Block duplicate filenames
 *  - Open a new `.txt` database file
 *  - Write all hash table (inverted index) contents to the file
 *
 * The data is stored in a formatted structure to allow future reloading.
 */

#include "IS.h"
#include <string.h>

/**
 * @brief Saves the complete inverted index database into a user-specified `.txt` file.
 *
 * This function performs the following:
 *  - Prompts the user for a filename
 *  - Validates that the filename ends with `.txt`
 *  - Checks for duplicate filenames in the Slist
 *  - Opens the file in write mode
 *  - Iterates through all 27 hash table indices
 *  - Writes each main node (word) and its subnodes (file info) into the file
 *
 * Format stored in the file:
 * @code
 * #| Index | Word | FileCount | Filename | WordCount |#
 * #|   0   | apple        |  2  | file1.txt |   3 |#
 * #|       |              |     | file2.txt |   1 |#
 * @endcode
 *
 * @param hTable Pointer to the hash table (array of hash_t pointers).
 * @param head Pointer to the file list used for duplication checking.
 *
 * @return SUCCESS if saving is completed, otherwise FAILURE.
 */
int saveDataBase(hash_t **hTable, Slist **head)
{
    char buf[256];
    printf("Enter the file name to save DataBase : ");
    scanf("%s", buf);

    char *str = strstr(buf, ".txt");

    if (str == NULL)
    {
        printf("Invalid file.\n only .txt file is considered!!!\n");
        return FAILURE;
    }

    int length = strlen(buf);

    if (str != &buf[length - 4])
    {
        printf("Invalid database file.\n only .txt file is considered!!!\n");
        return FAILURE;
    }

    if (checkDuplicates(*head, buf) == SUCCESS)
    {
        printf("INFO : You have entered a Duplicate file. Please enter a valid DataBase file to store Database!!!\n");
        return FAILURE;
    }

    FILE *fp = fopen(buf, "w");
    if (fp == NULL)
    {
        printf("Unable to open the file!!!\n");
        return FAILURE;
    }

    for (int i = 0; i < 27; i++)
    {
        if (hTable[i]->hNext == NULL)
            continue;

        mainNode_t *mNode = hTable[i]->hNext;
        if (mNode == NULL)
            continue;

        while (mNode != NULL)
        {
            subNode_t *sNode = mNode->subLink;

            fprintf(fp,
                    "#|  %2d   | %-12s |     %2d     | %-15s |     %2d      |#\n",
                    i, mNode->word, mNode->fileCount, sNode->fileName, sNode->wordCount);

            sNode = sNode->sNext;

            while (sNode)
            {
                fprintf(fp,
                        "#|       |              |            | %-15s |     %2d      |#\n",
                        sNode->fileName, sNode->wordCount);

                sNode = sNode->sNext;
            }

            mNode = mNode->mNext;
        }
    }

    fclose(fp);

    return SUCCESS;
}