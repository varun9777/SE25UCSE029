#include <stdio.h>
#include <string.h>

#define MAX_LINES 10
#define MAX_WORDS 100
#define MAX_ENTRIES 500   // store only non-zero values

char lines[MAX_LINES][200] = {
    "data structures are fun and data is powerful",
    "algorithms and data structures are important",
    "learning data structures takes time and practice",
    "practice makes concepts in data structures strong",
    "algorithms solve problems and data helps",
    "understanding structures and algorithms is useful",
    "data data data makes patterns visible",
    "practice and patience improve problem solving",
    "structures help organize data efficiently",
    "algorithms and structures go hand in hand"
};

char words[MAX_WORDS][20];

int lineCount = 10;
int wordCount = 0;

// sparse matrix structure
struct Entry {
    int row, col, value;
} sparse[MAX_ENTRIES];

int entryCount = 0;

// find word
int findWord(char *w) {
    for(int i = 0; i < wordCount; i++) {
        if(strcmp(words[i], w) == 0)
            return i;
    }
    return -1;
}

// add word
int addWord(char *w) {
    int idx = findWord(w);
    if(idx != -1) return idx;

    strcpy(words[wordCount], w);
    wordCount++;
    return wordCount - 1;
}

// build sparse matrix
void buildMatrix() {
    char temp[200];
    char *token;

    for(int i = 0; i < lineCount; i++) {
        strcpy(temp, lines[i]);
        token = strtok(temp, " ");

        while(token != NULL) {
            int col = addWord(token);

            // check if already exists
            int found = 0;
            for(int k = 0; k < entryCount; k++) {
                if(sparse[k].row == i && sparse[k].col == col) {
                    sparse[k].value++;
                    found = 1;
                    break;
                }
            }

            if(!found) {
                sparse[entryCount].row = i;
                sparse[entryCount].col = col;
                sparse[entryCount].value = 1;
                entryCount++;
            }

            token = strtok(NULL, " ");
        }
    }
}

// print
void printSparse() {
    printf("\nSparse Matrix (row col value):\n");
    for(int i = 0; i < entryCount; i++) {
        printf("%d %d %d\n", sparse[i].row, sparse[i].col, sparse[i].value);
    }
}

int main() {
    buildMatrix();
    printSparse();
    return 0;
}
