#ifndef IS_H
#define IS_H

#include <stdio.h>
#include <stdlib.h>

/**
 * @file IS.h
 * @brief Header file for the Inverted Search Engine project.
 *
 * This file contains all major data structures and function prototypes
 * used for building, updating, searching, displaying, and saving the
 * inverted index generated from multiple text files.
 */

/* ------------------------------------------------------------------------- */
/*                          DATA STRUCTURE DEFINITIONS                       */
/* ------------------------------------------------------------------------- */

/**
 * @struct node
 * @brief Node structure for storing input file names in a singly linked list.
 *
 * This linked list holds all valid input files provided through
 * command-line arguments. Duplicate and invalid files are filtered
 * before insertion.
 */
typedef struct node
{
    char str[256];        /**< File name string */
    struct node *link;    /**< Pointer to next file node */
} Slist;

/**
 * @struct mainNode
 * @brief Node of the hash table (Primary Index Node).
 *
 * Represents a unique word found across all files. Each main node
 * points to a subnode list containing all file names where this
 * word appears.
 */
typedef struct mainNode
{
    int fileCount;              /**< Number of files containing this word */
    char word[256];             /**< The actual word stored */
    struct subNode *subLink;    /**< Linked list of file occurrences */
    struct mainNode *mNext;     /**< Pointer to next word node in the hash bucket */
} mainNode_t;

/**
 * @struct subNode
 * @brief Stores file-specific details for each word.
 *
 * Each subNode represents an occurrence of a word in a particular file.
 */
typedef struct subNode
{
    char fileName[256];     /**< Name of the file where the word appears */
    int wordCount;          /**< Number of times the word appears in the file */
    struct subNode *sNext;  /**< Pointer to next subnode */
} subNode_t;

/**
 * @struct hashTable
 * @brief Hash table bucket structure.
 *
 * Each bucket contains:
 * - index: bucket number
 * - hNext: chain of mainNode_t for handling collisions
 */
typedef struct hashTable
{
    int index;               /**< Hash index number */
    struct mainNode *hNext;  /**< List of words hashed to this index */
} hash_t;

/* ------------------------------------------------------------------------- */
/*                            STATUS CODES                                   */
/* ------------------------------------------------------------------------- */

#define SUCCESS 1
#define FAILURE 0

/* ------------------------------------------------------------------------- */
/*                        FUNCTION PROTOTYPES                                */
/* ------------------------------------------------------------------------- */

/**
 * @brief Validates command-line arguments and stores valid files in a linked list.
 *
 * @param argc Number of command-line arguments.
 * @param argv Array of command-line argument strings.
 * @param head Pointer to head of the file linked list.
 *
 * @return SUCCESS if validation succeeds, else FAILURE.
 */
int validateCLA(int argc, char *argv[], Slist **head);

/**
 * @brief Inserts a new file name at the end of the Slist.
 *
 * @param head Pointer to head of the file list.
 * @param str File name to insert.
 *
 * @return SUCCESS if insertion succeeds, else FAILURE.
 */
int insertAtLast(Slist **head, char *str);

/**
 * @brief Prints all file names in the Slist.
 *
 * @param head Pointer to head of the file list.
 */
void print(Slist *head);

/**
 * @brief Checks whether a given file name already exists in the Slist.
 *
 * @param head Pointer to the file list.
 * @param str File name to check.
 *
 * @return 1 if duplicate exists, 0 otherwise.
 */
int checkDuplicates(Slist *head, char *str);

/**
 * @brief Builds the complete inverted search database from provided file list.
 *
 * @param head Pointer to list of input files.
 * @param mNode Pointer to main node pointer.
 * @param sNode Pointer to subnode pointer.
 * @param hTable Pointer to hash table.
 *
 * @return SUCCESS on success, FAILURE on errors.
 */
int createDataBase(Slist **head, mainNode_t **mNode, subNode_t **sNode, hash_t **hTable);

/**
 * @brief Computes the hash index for a given word.
 *
 * @param word Word to hash.
 *
 * @return Integer hash index.
 */
int getHashIndex(char *word);

/**
 * @brief Creates a new subNode representing a file occurrence.
 *
 * @param fileName Name of the file.
 *
 * @return Pointer to allocated subNode.
 */
subNode_t *createSubNode(const char *fileName);

/**
 * @brief Creates a new mainNode for storing a new word.
 *
 * @param word Word to store.
 * @param fileName Name of the file where the word first appears.
 *
 * @return Pointer to allocated mainNode.
 */
mainNode_t *createMainNode(const char *word, const char *fileName);

/**
 * @brief Displays the complete inverted index (hash table).
 *
 * @param hTable Pointer to hash table.
 *
 * @return SUCCESS on success, FAILURE on error.
 */
int displayHashTable(hash_t **hTable);

/**
 * @brief Searches for a specific word in the hash table.
 *
 * @param hTable Pointer to hash table.
 *
 * @return SUCCESS if found, otherwise FAILURE.
 */
int searchWord(hash_t **hTable);

/**
 * @brief Saves the inverted index to a .txt file.
 *
 * @param hTable Pointer to hash table.
 * @param head Pointer to file list (used for validation).
 *
 * @return SUCCESS if file is saved, else FAILURE.
 */
int saveDataBase(hash_t **hTable, Slist **head);

/**
 * @brief Updates the existing database when new files are added or deleted.
 *
 * @param head Pointer to updated file list.
 * @param mNode Pointer to main node pointer.
 * @param sNode Pointer to sub node pointer.
 * @param hTable Pointer to hash table.
 *
 * @return SUCCESS on success, FAILURE on errors.
 */
int updateDataBase(Slist **head, mainNode_t **mNode, subNode_t **sNode, hash_t **hTable);

/**
 * @brief Deletes a specific file name from the Slist (during update operation).
 *
 * @param head Pointer to head of file list.
 * @param fileName File name to delete.
 */
void deleteFileFromSlist(Slist **head, char *fileName);

/**
 * @brief Checks if a given file exists inside the hash table (in any subNode).
 *
 * @param hTable Pointer to hash table.
 * @param fileName Name of the file to check.
 *
 * @return 1 if exists, 0 otherwise.
 */
int fileExistsInHash(hash_t **hTable, char *fileName);

#endif