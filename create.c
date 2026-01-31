/**
 * @file createDataBase.c
 * @brief Contains functions for building the inverted index (database)
 *        from the list of input files.
 *
 * This module performs:
 *  - Reading each file word-by-word
 *  - Hashing words into 27 buckets (A-Z + others)
 *  - Creating main nodes (unique words)
 *  - Creating sub nodes (file entries and word counts)
 *  - Linking nodes properly to form an inverted index
 */

#include "IS.h"
#include <string.h>
#include <ctype.h>

/**
 * @brief Creates the complete inverted index database.
 *
 * For every file in Slist:
 *  - Opens file and scans each word
 *  - Converts the first character to a hash index
 *  - Handles three major cases:
 *
 * ### Case 1: Bucket empty  
 * A new main node is created and attached directly.
 *
 * ### Case 2: Bucket not empty  
 * - Search for existing word  
 * - If found → update/append subNodes  
 * - If not found → append new mainNode
 *
 * The structure created:
 *
 * ```
 * hash[index] → mainNode(word1) → mainNode(word2) ...
 *                    |                    |
 *                subNode(file1)       subNode(file1)
 *                    |
 *                subNode(file2)
 * ```
 *
 * @param head Pointer to list of input files.
 * @param mNode Unused parameter (kept for consistency with project structure).
 * @param sNode Unused parameter (kept for consistency with project structure).
 * @param hTable Hash table (array of 27 buckets).
 *
 * @return SUCCESS if database creation succeeds for all files.
 * @return FAILURE if any file cannot be opened or memory allocation fails.
 */
int createDataBase(Slist **head, mainNode_t **mNode, subNode_t **sNode, hash_t **hTable)
{
    (void)mNode;  // silence unused parameter warning
    (void)sNode;  // silence unused parameter warning

    Slist *temp = *head;

    while(temp)
    {
        FILE *fp = fopen(temp->str, "r");
        if(fp == NULL)
        {
            printf("ERROR : Unable to Open File!!!\n");
            return FAILURE;
        }

        char buffer[256];

        while(fscanf(fp, "%s", buffer) != EOF)
        {
            int index = getHashIndex(buffer);

            /* ---------------------- Case 1: Empty bucket ----------------------- */
            if(hTable[index]->hNext == NULL)
            {
                hTable[index]->hNext = createMainNode(buffer, temp->str);
                if(!(hTable[index]->hNext))
                    return FAILURE;

                continue;
            }

            /* ---------------------- Case 2: Bucket NOT empty ------------------ */

            mainNode_t *mptr = hTable[index]->hNext;
            mainNode_t *mprev = NULL;
            int flag = 0;

            /* ------------------ Case 2.1: Word already exists ------------------ */
            while(mptr)
            {
                if(strcmp(mptr->word, buffer) == 0)
                {
                    flag = 1;
                    break;
                }
                mprev = mptr;
                mptr = mptr->mNext;
            }

            if(flag)
            {
                subNode_t *sptr = mptr->subLink;
                subNode_t *sprev = NULL;
                int fileFound = 0;

                /* ------------ Case 2.1.a: Same file already recorded ------------ */
                while(sptr)
                {
                    if(strcmp(sptr->fileName, temp->str) == 0)
                    {
                        sptr->wordCount++;
                        fileFound = 1;
                        break;
                    }
                    sprev = sptr;
                    sptr = sptr->sNext;
                }

                /* ------------ Case 2.1.b: Word exists but new file -------------- */
                if(!fileFound)
                {
                    subNode_t *subNew = createSubNode(temp->str);
                    if(!(subNew))
                        return FAILURE;

                    if(sprev != NULL)
                        sprev->sNext = subNew;
                    else
                        mptr->subLink = subNew;

                    mptr->fileCount++;
                }
            }
            /* ------------------ Case 2.2: Word NOT present --------------------- */
            else
            {
                mainNode_t *newNode = createMainNode(buffer, temp->str);
                if(!(newNode))
                    return FAILURE;

                if(mprev != NULL)
                    mprev->mNext = newNode;
                else
                    hTable[index]->hNext = newNode;
            }
        }

        fclose(fp);
        temp = temp->link;
    }
    return SUCCESS;
}

/**
 * @brief Computes hash index for a given word.
 *
 * Rules:
 * - If first character is alphabetic:
 *      Convert to lowercase and return index 0–25
 * - Else:
 *      Return index 26 (special bucket for non-alphabetic words)
 *
 * @param word The word whose hash index is required.
 * @return Integer hash index (0–26).
 */
int getHashIndex(char *word)
{
    char ch = word[0];

    if(isalpha(ch))
    {
        if(islower(ch))
            return ch - 'a';
        else
            return tolower(ch) - 'a';
    }

    return 26;
}

/**
 * @brief Creates and initializes a new subNode.
 *
 * A subNode represents:
 * - File name where the word appears
 * - Word count (initialized to 1)
 *
 * @param fileName Name of the file.
 * @return Pointer to newly created subNode or NULL if memory allocation fails.
 */
subNode_t *createSubNode(const char *fileName)
{
    subNode_t *subNew = malloc(sizeof(subNode_t));
    if(subNew == NULL)
        return NULL;

    strcpy(subNew->fileName, fileName);
    subNew->wordCount = 1;
    subNew->sNext = NULL;

    return subNew;
}

/**
 * @brief Creates and initializes a mainNode.
 *
 * A mainNode represents:
 * - A unique word in the database
 * - First file where it was found
 * - Pointer to subNode list
 *
 * @param word The word for the mainNode.
 * @param fileName First file in which the word appears.
 *
 * @return Pointer to newly created mainNode or NULL if allocation fails.
 */
mainNode_t *createMainNode(const char *word, const char *fileName)
{
    mainNode_t *newNode = malloc(sizeof(mainNode_t));
    if(newNode == NULL)
        return NULL;

    newNode->fileCount = 1;
    strcpy(newNode->word, word);
    newNode->mNext = NULL;

    newNode->subLink = createSubNode(fileName);
    if(!(newNode->subLink))
    {
        free(newNode);
        return NULL;
    }

    return newNode;
}