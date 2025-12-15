#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct Node
{
        char *aRow;
        int iCount;
        struct Node *pNext;
        struct Node *pPrev;
} NODE;


NODE *readStream(NODE *pStart, FILE *stream)
{
    NODE *pNew = NULL;
    NODE *ptr = NULL;
    char line[1024];

    while (fgets(line, sizeof(line), stream) != NULL) {

        line[strcspn(line, "\n")] = '\0';

        if ((pNew = malloc(sizeof(NODE))) == NULL) {
            fprintf(stderr, "malloc failed\n");
            exit(1);
        }

        if ((pNew->aRow = malloc(strlen(line) + 1)) == NULL) {
            fprintf(stderr, "malloc failed\n");
            free(pNew);
            exit(1);
        }

        strcpy(pNew->aRow, line);
        pNew->iCount = 1;
        pNew->pNext = NULL;
        pNew->pPrev = NULL;

        if (pStart == NULL) {
            pStart = pNew;
        } else {
            ptr = pStart;
            while (ptr->pNext != NULL) {
                ptr = ptr->pNext;
            }
            ptr->pNext = pNew;
            pNew->pPrev = ptr;
        }
    }

    return pStart;
}

NODE *reverseList(NODE *pHead) {

    NODE *pCurrent = pHead;
    NODE *pTemp = NULL;

    while (pCurrent != NULL) {

        // Swapping the pointers for next and previous
        pTemp = pCurrent -> pPrev;
        pCurrent -> pPrev = pCurrent -> pNext;
        pCurrent -> pNext = pTemp; 

        // Move forward using original pointer
        pCurrent = pCurrent -> pPrev;
    }

    if (pTemp != NULL) {
        pHead = pTemp -> pPrev;
    }

    return pHead;    
}


int main(int argc, char *argv[]) {

    FILE *pInput = NULL;
    FILE *pOutput = NULL;
    NODE *pHead = NULL;
    NODE  *ptr = NULL;

    if (argc > 3) {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }

    if (argc == 1) {
        pInput = stdin;
    } else {
        pInput = fopen(argv[1], "r");
        if (pInput == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            exit(1);
        }
    }

    if (argc == 3) {

        if (strcmp(argv[1], argv[2]) == 0) {
            fprintf(stderr, "Input and output file must differ\n");
            exit(1);
        }

        pOutput = fopen(argv[2], "w");
        if (pOutput == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[2]);
            exit(1);
        }
    } else {
        pOutput = stdout;
    }

    pHead = readStream(NULL, pInput);
    pHead = reverseList(pHead);

    ptr = pHead;
    while (ptr != NULL) {
        fprintf(pOutput, "%s\n", ptr->aRow);
        ptr = ptr->pNext;
    }

    if (pInput != stdin) {
        fclose(pInput);
    }

    if (pOutput != stdout) {
        fclose(pOutput);
    }

    return 0;
}