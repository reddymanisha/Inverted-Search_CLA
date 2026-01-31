/**
 * @file display.c
 * @brief Contains the function to display the hash table contents for the Inverted Search project.
 *
 * This file prints the hash table in a formatted table showing:
 *  - Hash index
 *  - Word
 *  - Number of files containing the word
 *  - Filenames
 *  - Word count in each file
 *
 * It helps visualize the stored inverted index structure.
 */

#include "IS.h"

/**
 * @brief Displays the complete hash table in a structured tabular format.
 *
 * This function iterates through all 27 indices of the hash table (A–Z + others).
 * For each index, if the main node exists, it prints:
 *  - The index
 *  - The word stored in that main node
 *  - The number of files where the word appears
 *  - Filename(s)
 *  - Word count(s)
 *
 * If a word appears in multiple files, the first file is printed in the main row,
 * and subsequent files are printed in additional aligned rows.
 *
 * @param hTable Pointer to the hash table (array of pointers to hash_t).
 *
 * @return SUCCESS after printing all entries.
 */
int displayHashTable(hash_t **hTable)
{
    printf("--------------------------------------------------------------------------\n");
    printf("| Index |     Word     | File Count |    Filename     | Word Count |\n");
    printf("--------------------------------------------------------------------------\n");

    for(int i = 0; i < 27; i++)
    {
        if(hTable[i] -> hNext == NULL)
            continue;

        mainNode_t *mNode = hTable[i] -> hNext;
        if(mNode == NULL)
            continue;
        
        while(mNode != NULL)
        {
            subNode_t *sNode = mNode -> subLink;

            printf("|  %2d   | %-12s |     %2d     | %-15s |     %2d      |\n",
                   i, mNode->word, mNode->fileCount, sNode->fileName, sNode->wordCount);

            sNode = sNode->sNext;

            while(sNode)
            {
                printf("|       |              |            | %-15s |     %2d      |\n",
                       sNode->fileName, sNode->wordCount);

                sNode = sNode->sNext;
            }

            mNode = mNode->mNext;
        }
    }

    printf("--------------------------------------------------------------------------\n");

    return SUCCESS;
}