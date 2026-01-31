/**
 * @file search.c
 * @brief Contains the function to search for a specific word in the inverted index.
 *
 * This file handles the logic required to:
 *  - Accept a word from the user
 *  - Compute its hash index
 *  - Traverse the hash table to find the word
 *  - Display all filenames and word counts where it appears
 */

#include "IS.h"
#include <string.h>

/**
 * @brief Searches for a given word in the hash table and displays its occurrences.
 *
 * This function:
 *  - Prompts the user to enter a word
 *  - Computes the hash index using getHashIndex()
 *  - Traverses the linked list at that index
 *  - If found, prints:
 *      - Number of files containing the word
 *      - Filename and count of occurrences in each file
 *  - If not found, prints an appropriate message
 *
 * @param hTable Pointer to the hash table (array of hash_t pointers).
 *
 * @return SUCCESS if the word is found, otherwise FAILURE.
 */
int searchWord(hash_t **hTable)
{
    char word[256];
    printf("Enter the word you want to search : ");
    scanf("%s", word);

    int index = getHashIndex(word);

    if (hTable[index]->hNext == NULL)
    {
        printf("The word you entered is not present!!!\n");
        return FAILURE;
    }

    mainNode_t *mNode = hTable[index]->hNext;
    subNode_t *sNode = mNode->subLink;

    while (mNode)
    {
        if (strcmp(word, mNode->word) == 0)
        {
            printf("The word %s present in %d Files\n", word, mNode->fileCount);

            while (sNode)
            {
                printf("%s : %d times\n", sNode->fileName, sNode->wordCount);

                sNode = sNode->sNext;
            }
            return SUCCESS;
        }
        mNode = mNode->mNext;
    }

    printf("The word you entered is not present!!!\n");
    return FAILURE;
}