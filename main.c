/*Ιμπραΐμ Ελφαχάμ
2022202300052
dit23052@go.uop.gr*/

#include "submain.h"

/*Ιμπραΐμ Ελφαχάμ
2022202300052
dit23052@go.uop.gr*/

#include "submain.h"

hashBucket hashTable[DICTIONARYSIZE];// This was changed from char to hash to do the 2nd excersize

unsigned int strToHash(char* str){// Hash type djb2 one of or the fastest hash types known to man! and robots ig
    unsigned int hash = 0;
    while(*str){
        hash = *str + 31 * hash;
        str++;
    }
    return hash % DICTIONARYSIZE;
}

void insert(char* w){ // here is the magic to make tea -> aet

    char sorted[256];// It's 256 incase there's a massive word! You never know!
    getSorted(w, sorted);// It's made  (yes saame from search)

    unsigned int hv = strToHash(sorted); // hv = Hashvalue same here
    unsigned int x = hv;
    int col = 0; // Collissions(a check to see if we got full for ANY reason like someone changing the define, who would do that?)

    while(hashTable[x].sort != NULL){ //.sort
        if (strcmp(hashTable[x].sort, sorted) == 0){ //.sort and sorted
            // also this is if we found the same word
            break;
        }

        x = (x + 1) % DICTIONARYSIZE;
        col++;// and here's the code for that!
        if(col >= DICTIONARYSIZE){
            printf("It's full mf!");// Yes this is a inappropiate comment but we both know we ain't gonna see it, unless you want to
            return;
        }
    }

    hashTable[x].sort = (char*)malloc((strlen(sorted) + 1) *sizeof(char));
    if(hashTable[x].sort == NULL){
        printf("Memory allocation was succeded unsuccesfully!\n");
        return;
    }
    strcpy(hashTable[x].sort, sorted); //damn this, I was looking for the bug for 10 minutes

    //down here and after is new code to make them chains possible!
    node* newnode = (node*)malloc(sizeof(node));
    if (newnode == NULL){
        printf("Memory allocation was succeded unsuccesfully!\n");
        return;
    }
    newnode->word = (char*)malloc((strlen(w) + 1) *sizeof(char));
    strcpy(newnode->word, w);

    newnode->next = hashTable[x].head;
    hashTable[x].head = newnode;
}

void search(char* w){// changes were made to take the struct for quicksort

    char sorted[256];// It's 256 incase there's a massive word! You never know!
    getSorted(w, sorted);// It's made

    unsigned int hv = strToHash(sorted); // hv = Hashvalue also the value is changed
    unsigned int x = hv;
    int step = 0; //steps taken

    while (hashTable[x].sort != NULL && step < DICTIONARYSIZE ){
        // if word was found
        if(strcmp(hashTable[x].sort, sorted) == 0){
            //printf("The word '%s' has been found!\nAt position: %d\nWith a hash value of: %u\n", w, num, hv); old print num was for some reason not working sooo fuck it
            printf("Found! Hash Value: %u, Position: %u\n", hv, x);
            printf("List found: ");

            int count = 0;
            node* curr = hashTable[x].head;
            while(curr != NULL){
                if(count > 0){
                    printf(" -> ");
                }
                printf("%s", curr->word);
                curr = curr->next;
                count++;
            }
            printf("\n");
            return;
        }

        x = (x + 1) % DICTIONARYSIZE; 
        step++;
    }

    printf("Word has not been found!\n");
}

void start_dic(){
    for (int i = 0; i < DICTIONARYSIZE; i++){
        hashTable[i].sort = NULL;//Cleans of any junk
        hashTable[i].head = NULL;
    }
}

void swap(char* a, char* b){
    char t = *a;
    *a = *b;
    *b = t;
}

int partition(char* arr, int low, int high){
    char pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++){
        if (arr[j] < pivot){
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void QuickSort(char* arr, int low, int high){
    if (low < high){
        int pi = partition(arr, low, high);
        QuickSort(arr, low, pi - 1);
        QuickSort(arr, pi + 1, high);
    }
}

void getSorted(char* source, char* destination){ //The connection to hash and quicksort!
    strcpy(destination, source); // A copy of the word is made
    QuickSort(destination, 0, strlen(destination) - 1); // and it will be quicksorted! :D
}

void giveStatsMan(){
    int max = -1; // Biggest chain
    int pos_max = -1;// Where the largest tree is located

    for(int i = 0; i< DICTIONARYSIZE; i++){
        if(hashTable[i].sort != NULL){
            int current = 0;
            node* cur = hashTable[i].head;

            while(cur != NULL){
                current++;
                cur = cur->next;
            }

            if(current > max){
                max = current;
                pos_max = i;
            }
        }
    }

    if(pos_max != -1){

        //Alot of printf's for this eh?
        printf("The biggest chain is with the word: %s\n", hashTable[pos_max].sort);
        printf("At the hash position: %d\n", pos_max);
        printf("With total words: %d\n", max);
        printf("The chain looks like: ");
        int count = 0;
        node* curr = hashTable[pos_max].head;
            while(curr != NULL){
                if(count > 0){
                    printf(" -> ");
                }
                printf("%s", curr->word);
                curr = curr->next;
                count++;
            }
            printf("\n");
        return;
    }
    else
        return;
}

int main(){
    //printf("Allo");
    start_dic();//pretty clean!

    FILE *file = fopen("dictionary.txt", "r");
    if (file == NULL){
        printf("The file does not exist! Make sure it's in the same folder or named 'dictionary'");
        return 0;
    }
    int y = 1;
    do{
        int num;
        printf("How many words should the program read? ");
        scanf("%d", &num);

        char read[256]; // Just incase there's a massive word
        int c = 0;

        while(c < num && fscanf(file, "%s", read) != EOF){
            insert(read);
            c++;
        }
        printf("The number of words were added succesfully!\n");

        /*printf("Would you like to see the biggest chain that was made? (y/n)\n");
        scanf("%s", read);

        read[strcspn(read, "\n")] = '\0'; //makin it clean!
        if (strcmp(read, "y") == 0)
            giveStatsMan();*/ // You can see the biggest list here! great isn't it?
        
        do{
            printf("Please enter a word you want to look for or enter 'exit' to exit the search engine: ");
            scanf("%s", read);

            read[strcspn(read, "\n")] = '\0'; //makin it clean!
            //char end[512];
            //clean(read, end) part of code from the previous project, was not needed 

            if (strcmp(read, "exit") == 0){
                y = 0; 
                break;
            }
            else 
                search(read);// it reads! :O

        }while(1);

        if (!y){
            printf("Would you like to add more words? (y/n)? ");
            scanf("%s", read);

            read[strcspn(read, "\n")] = '\0';

            if (strcmp(read, "n") == 0){
                printf("Goodbye!");
                fclose(file);                
                return 0;
            }
            else
                continue;
        }

    }while(1);

    printf("if you read this something very wrong happened! :D\n");
    return 0;
}
