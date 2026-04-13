#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define MAX_NZ   100

typedef struct {
    int row;
    int col;
    int value;
} Element;

typedef struct {
    int rows;
    int cols;
    int count;
    Element data[MAX_NZ];
} SparseMatrix;

void         inputMatrix          (int mat[][MAX_COLS], int *r, int *c);
SparseMatrix convertToSparse      (int mat[][MAX_COLS], int r, int c);
void         displayOriginal      (int mat[][MAX_COLS], int r, int c);
void         displaySparse        (SparseMatrix *sp);
SparseMatrix addSparse            (SparseMatrix *A, SparseMatrix *B);
void         memoryComparisonBoth (int rA, int cA, int rB, int cB,
                                   SparseMatrix *spA, SparseMatrix *spB);
void         printLine            (char ch, int n);

int main() {
    int choice;
    int matA[MAX_ROWS][MAX_COLS];
    int matB[MAX_ROWS][MAX_COLS];
    int rA = 0, cA = 0, rB = 0, cB = 0;
    int matrixAEntered = 0, matrixBEntered = 0;

    memset(matA, 0, sizeof(matA));
    memset(matB, 0, sizeof(matB));

    SparseMatrix spA = {0}, spB = {0}, spSum = {0};

    printLine('=', 55);
    printf("       SPARSE MATRIX MANAGER - DS Mini Project\n");
    printLine('=', 55);

    while (1) {
        printf("\n");
        printLine('-', 55);
        printf("  MENU\n");
        printLine('-', 55);
        printf("  1. Input Matrix A\n");
        printf("  2. Input Matrix B\n");
        printf("  3. Display Matrix A and B\n");
        printf("  4. Display Sparse Representation of A and B\n");
        printf("  5. Add Matrix A + B\n");
        printf("  6. Memory Comparison for Matrix A and B\n");
        printf("  7. Exit\n");
        printLine('-', 55);
        printf("  Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {

        case 1:
            printf("\n  [Matrix A]\n");
            memset(matA, 0, sizeof(matA));
            inputMatrix(matA, &rA, &cA);
            spA = convertToSparse(matA, rA, cA);
            matrixAEntered = 1;
            printf("  Matrix A saved. Non-zero elements: %d\n", spA.count);
            break;

        case 2:
            printf("\n  [Matrix B]\n");
            memset(matB, 0, sizeof(matB));
            inputMatrix(matB, &rB, &cB);
            spB = convertToSparse(matB, rB, cB);
            matrixBEntered = 1;
            printf("  Matrix B saved. Non-zero elements: %d\n", spB.count);
            break;

        case 3:
            if (!matrixAEntered || !matrixBEntered) {
                printf("\n  Please enter both Matrix A and B first.\n");
                break;
            }
            printf("\n");
            printLine('=', 55);
            printf("  ORIGINAL MATRIX A AND MATRIX B\n");
            printLine('=', 55);
            printf("\n  ===== MATRIX A  (%d x %d) =====\n\n", rA, cA);
            displayOriginal(matA, rA, cA);
            printf("\n  ===== MATRIX B  (%d x %d) =====\n\n", rB, cB);
            displayOriginal(matB, rB, cB);
            break;

        case 4:
            if (!matrixAEntered || !matrixBEntered) {
                printf("\n  Please enter both Matrix A and B first.\n");
                break;
            }
            printf("\n");
            printLine('=', 55);
            printf("  SPARSE REPRESENTATION OF MATRIX A AND MATRIX B\n");
            printLine('=', 55);
            printf("\n  ===== MATRIX A =====\n\n");
            displaySparse(&spA);
            printf("\n  ===== MATRIX B =====\n\n");
            displaySparse(&spB);
            break;

        case 5:
            if (!matrixAEntered || !matrixBEntered) {
                printf("\n  Please enter both Matrix A and B first.\n");
                break;
            }
            if (spA.rows != spB.rows || spA.cols != spB.cols) {
                printf("\n  Both matrices must have the same dimensions.\n");
                printf("  Matrix A: %d x %d\n", spA.rows, spA.cols);
                printf("  Matrix B: %d x %d\n", spB.rows, spB.cols);
                break;
            }
            spSum = addSparse(&spA, &spB);
            printf("\n  Result of A + B:\n\n");
            displaySparse(&spSum);
            break;

        case 6:
            if (!matrixAEntered || !matrixBEntered) {
                printf("\n  Please enter both Matrix A and B first.\n");
                break;
            }
            memoryComparisonBoth(rA, cA, rB, cB, &spA, &spB);
            break;

        case 7:
            printf("\n  Goodbye!\n\n");
            printLine('=', 55);
            return 0;

        default:
            printf("\n  Invalid choice. Enter a number from 1 to 7.\n");
        }
    }
}

/* ------------------------------------------------------------------ */

void printLine(char ch, int n) {
    for (int i = 0; i < n; i++) printf("%c", ch);
    printf("\n");
}

void inputMatrix(int mat[][MAX_COLS], int *r, int *c) {
    printf("  Enter rows (max %d): ", MAX_ROWS);
    scanf("%d", r);
    printf("  Enter cols (max %d): ", MAX_COLS);
    scanf("%d", c);

    if (*r > MAX_ROWS) { *r = MAX_ROWS; printf("  (clamped to %d)\n", MAX_ROWS); }
    if (*c > MAX_COLS) { *c = MAX_COLS; printf("  (clamped to %d)\n", MAX_COLS); }
    if (*r < 1) *r = 1;
    if (*c < 1) *c = 1;

    printf("  Enter elements row by row:\n");
    for (int i = 0; i < *r; i++) {
        printf("  Row %d: ", i + 1);
        for (int j = 0; j < *c; j++) {
            scanf("%d", &mat[i][j]);
        }
    }
}

SparseMatrix convertToSparse(int mat[][MAX_COLS], int r, int c) {
    SparseMatrix sp;
    sp.rows  = r;
    sp.cols  = c;
    sp.count = 0;

    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            if (mat[i][j] != 0 && sp.count < MAX_NZ) {
                sp.data[sp.count].row   = i;
                sp.data[sp.count].col   = j;
                sp.data[sp.count].value = mat[i][j];
                sp.count++;
            }
        }
    }
    return sp;
}

void displayOriginal(int mat[][MAX_COLS], int r, int c) {
    for (int i = 0; i < r; i++) {
        printf("  ");
        for (int j = 0; j < c; j++) {
            printf("%5d", mat[i][j]);
        }
        printf("\n");
    }
}

void displaySparse(SparseMatrix *sp) {
    printf("  Matrix size : %d x %d\n", sp->rows, sp->cols);
    printf("  Non-zero    : %d\n\n", sp->count);

    if (sp->count == 0) {
        printf("  All elements are zero, nothing to show.\n");
        return;
    }

    printf("  +-------+-------+---------+\n");
    printf("  |  Row  |  Col  |  Value  |\n");
    printf("  +-------+-------+---------+\n");
    for (int i = 0; i < sp->count; i++) {
        printf("  |  %3d  |  %3d  |  %5d  |\n",
               sp->data[i].row,
               sp->data[i].col,
               sp->data[i].value);
    }
    printf("  +-------+-------+---------+\n");
}

SparseMatrix addSparse(SparseMatrix *A, SparseMatrix *B) {
    SparseMatrix result;
    result.rows  = A->rows;
    result.cols  = A->cols;
    result.count = 0;

    int i = 0, j = 0;

    while (i < A->count && j < B->count) {
        int posA = A->data[i].row * A->cols + A->data[i].col;
        int posB = B->data[j].row * B->cols + B->data[j].col;

        if (posA < posB) {
            if (result.count < MAX_NZ)
                result.data[result.count++] = A->data[i];
            i++;
        } else if (posA > posB) {
            if (result.count < MAX_NZ)
                result.data[result.count++] = B->data[j];
            j++;
        } else {
            int sum = A->data[i].value + B->data[j].value;
            if (sum != 0 && result.count < MAX_NZ) {
                result.data[result.count].row   = A->data[i].row;
                result.data[result.count].col   = A->data[i].col;
                result.data[result.count].value = sum;
                result.count++;
            }
            i++;
            j++;
        }
    }

    while (i < A->count && result.count < MAX_NZ)
        result.data[result.count++] = A->data[i++];

    while (j < B->count && result.count < MAX_NZ)
        result.data[result.count++] = B->data[j++];

    return result;
}

void memoryComparisonBoth(int rA, int cA, int rB, int cB,
                           SparseMatrix *spA, SparseMatrix *spB) {
    int normalMemA     = rA * cA * (int)sizeof(int);
    int sparseOverhead = 3  * (int)sizeof(int);
    int sparseDataMemA = spA->count * (int)sizeof(Element);
    int sparseMemA     = sparseOverhead + sparseDataMemA;
    int savingA        = normalMemA - sparseMemA;
    float sparsityA    = 100.0f * (1.0f - (float)spA->count / (float)(rA * cA));

    int normalMemB     = rB * cB * (int)sizeof(int);
    int sparseDataMemB = spB->count * (int)sizeof(Element);
    int sparseMemB     = sparseOverhead + sparseDataMemB;
    int savingB        = normalMemB - sparseMemB;
    float sparsityB    = 100.0f * (1.0f - (float)spB->count / (float)(rB * cB));

    printf("\n");
    printLine('=', 55);
    printf("  MEMORY COMPARISON FOR MATRIX A AND MATRIX B\n");
    printLine('=', 55);

    printf("\n  ===== MATRIX A =====\n");
    printLine('-', 55);
    printf("  Matrix size       : %d x %d = %d elements\n", rA, cA, rA * cA);
    printf("  Non-zero elements : %d\n", spA->count);
    printf("  Sparsity          : %.1f%% zeros\n\n", sparsityA);
    printf("  Normal (dense) storage:\n");
    printf("    %d x %d x %d bytes = %d bytes\n",
           rA, cA, (int)sizeof(int), normalMemA);
    printf("\n  Sparse (triplet) storage:\n");
    printf("    Overhead (rows/cols/count)     = %d bytes\n", sparseOverhead);
    printf("    Data (%d triplets x %d bytes)  = %d bytes\n",
           spA->count, (int)sizeof(Element), sparseDataMemA);
    printf("    Total                          = %d bytes\n", sparseMemA);
    printf("\n");
    if      (savingA > 0) printf("  Sparse storage saves %d bytes.\n", savingA);
    else if (savingA < 0) printf("  Sparse uses %d more bytes (matrix too dense).\n", -savingA);
    else                  printf("  Both use the same amount of memory.\n");

    printf("\n  ===== MATRIX B =====\n");
    printLine('-', 55);
    printf("  Matrix size       : %d x %d = %d elements\n", rB, cB, rB * cB);
    printf("  Non-zero elements : %d\n", spB->count);
    printf("  Sparsity          : %.1f%% zeros\n\n", sparsityB);
    printf("  Normal (dense) storage:\n");
    printf("    %d x %d x %d bytes = %d bytes\n",
           rB, cB, (int)sizeof(int), normalMemB);
    printf("\n  Sparse (triplet) storage:\n");
    printf("    Overhead (rows/cols/count)     = %d bytes\n", sparseOverhead);
    printf("    Data (%d triplets x %d bytes)  = %d bytes\n",
           spB->count, (int)sizeof(Element), sparseDataMemB);
    printf("    Total                          = %d bytes\n", sparseMemB);
    printf("\n");
    if      (savingB > 0) printf("  Sparse storage saves %d bytes.\n", savingB);
    else if (savingB < 0) printf("  Sparse uses %d more bytes (matrix too dense).\n", -savingB);
    else                  printf("  Both use the same amount of memory.\n");

    printLine('=', 55);
}