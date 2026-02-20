/*Ιμπραΐμ Ελφαχάμ
2022202300052
dit23052@go.uop.gr*/

#ifndef submain
#define submain

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DICTIONARYSIZE 200000

typedef struct{
    char *word;
    struct node* next;
}node; 

typedef struct {
    char* sort; // the "key" ig
    node* head; //The list (x -> y)
}hashBucket; //Τελικά το κάνω!

extern hashBucket hashTable[DICTIONARYSIZE]; // way to say that it exists else where (main2.c)

//Needed for exercise 1
unsigned int strToHash(char* str); // unsigned int so no negatives
void insert(char* w);
void search(char* w);
void start_dic();
//void clean(char *temp, char *end);

//and 2
void swap(char* a, char* b); // it's in the name, swap em char's
int partition(char* arr, int low, int high); // Both partition and Quicksort 
void QuickSort(char* arr, int low, int high); // were found in the internet, if you'd like source will be given!
void giveStatsMan(); // I want to know the biggest list!

#endif