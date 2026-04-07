/*
 * ╔══════════════════════════════════════════════════════════════╗
 *   SPARSE MATRIX MANAGER  ·  Data Structures Mini Project
 *   A friendly tool to understand how sparse matrices work!
 * ╚══════════════════════════════════════════════════════════════╝
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100
#define MAX_SIZE     10

#ifdef _WIN32
#include <windows.h>
#endif

/* ── ANSI Color & Style codes ─────────────────────────────────── */
#define RESET      "\033[0m"
#define BOLD       "\033[1m"
#define DIM        "\033[2m"

#define RED        "\033[91m"
#define GREEN      "\033[92m"
#define YELLOW     "\033[93m"
#define BLUE       "\033[94m"
#define MAGENTA    "\033[95m"
#define CYAN       "\033[96m"
#define WHITE      "\033[97m"
#define ORANGE     "\033[38;5;214m"
#define TEAL       "\033[38;5;43m"

/* ── Data Structures ──────────────────────────────────────────── */
typedef struct { int row, col, value; } Element;
typedef struct { int rows, cols, count; Element data[MAX_ELEMENTS]; } SparseMatrix;

/* ── Prototypes ───────────────────────────────────────────────── */
void         banner();
void         showMenu();
void         pausePrompt();
void         inputMatrix(int mat[][MAX_SIZE], int r, int c);
void         displayMatrix(int mat[][MAX_SIZE], int r, int c);
SparseMatrix convertToSparse(int mat[][MAX_SIZE], int r, int c);
void         displaySparse(SparseMatrix sp, const char *label);
void         reconstructMatrix(SparseMatrix sp, int mat[][MAX_SIZE]);
SparseMatrix addSparseMatrices(SparseMatrix A, SparseMatrix B);
void         memoryComparison(int rows, int cols, int nonZero);
void         sectionHeader(const char *title, const char *color);

/* ══════════════════════════════════════════════════════════════ */
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    int choice;
    int mat1[MAX_SIZE][MAX_SIZE] = {0};
    int mat2[MAX_SIZE][MAX_SIZE] = {0};
    SparseMatrix sp1 = {0}, sp2 = {0}, spSum = {0};
    int rows1=0,cols1=0,rows2=0,cols2=0,m1=0,m2=0;

    banner();

    do {
        showMenu();
        printf(CYAN BOLD "  ➤  Your choice: " RESET);
        scanf("%d", &choice);
        printf("\n");

        switch (choice) {

        case 1:
            sectionHeader("INPUT — Matrix 1", BLUE);
            printf(WHITE "  How many rows?    " RESET); scanf("%d",&rows1);
            printf(WHITE "  How many columns? " RESET); scanf("%d",&cols1);
            if (rows1<=0||cols1<=0||rows1>MAX_SIZE||cols1>MAX_SIZE){
                printf(RED "\n  ✗  Size must be 1–%d.\n" RESET, MAX_SIZE); break;}
            printf(DIM "\n  Enter elements one by one (use 0 for empty spots):\n\n" RESET);
            inputMatrix(mat1,rows1,cols1);
            sp1=convertToSparse(mat1,rows1,cols1); m1=1;
            printf(GREEN "\n  ✔  Matrix 1 saved! " RESET DIM "(%d non-zero / %d total)\n" RESET,
                   sp1.count, rows1*cols1);
            pausePrompt(); break;

        case 2:
            sectionHeader("INPUT — Matrix 2", MAGENTA);
            printf(WHITE "  How many rows?    " RESET); scanf("%d",&rows2);
            printf(WHITE "  How many columns? " RESET); scanf("%d",&cols2);
            if (rows2<=0||cols2<=0||rows2>MAX_SIZE||cols2>MAX_SIZE){
                printf(RED "\n  ✗  Size must be 1–%d.\n" RESET, MAX_SIZE); break;}
            printf(DIM "\n  Enter elements one by one (use 0 for empty spots):\n\n" RESET);
            inputMatrix(mat2,rows2,cols2);
            sp2=convertToSparse(mat2,rows2,cols2); m2=1;
            printf(GREEN "\n  ✔  Matrix 2 saved! " RESET DIM "(%d non-zero / %d total)\n" RESET,
                   sp2.count, rows2*cols2);
            pausePrompt(); break;

        case 3:
            if(!m1&&!m2){printf(YELLOW "  ⚠  No matrix entered yet!\n" RESET);pausePrompt();break;}
            if(m1){sectionHeader("Original Matrix 1",BLUE);
                   printf(DIM "  Zeros are dimmed · Non-zeros are bright\n\n" RESET);
                   displayMatrix(mat1,rows1,cols1);}
            if(m2){sectionHeader("Original Matrix 2",MAGENTA);
                   printf(DIM "  Zeros are dimmed · Non-zeros are bright\n\n" RESET);
                   displayMatrix(mat2,rows2,cols2);}
            pausePrompt(); break;

        case 4:
            if(!m1&&!m2){printf(YELLOW "  ⚠  No matrix entered yet!\n" RESET);pausePrompt();break;}
            if(m1) displaySparse(sp1,"Matrix 1");
            if(m2) displaySparse(sp2,"Matrix 2");
            pausePrompt(); break;

        case 5:
            if(!m1||!m2){printf(YELLOW "  ⚠  Enter BOTH matrices first.\n" RESET);pausePrompt();break;}
            if(rows1!=rows2||cols1!=cols2){
                printf(RED "  ✗  Sizes don't match! (%dx%d vs %dx%d)\n" RESET,rows1,cols1,rows2,cols2);
                pausePrompt();break;}
            sectionHeader("Matrix Addition  ( A + B )", TEAL);
            spSum=addSparseMatrices(sp1,sp2);
            displaySparse(spSum,"Result  A + B");
            int rmat[MAX_SIZE][MAX_SIZE]={0};
            reconstructMatrix(spSum,rmat);
            printf(TEAL BOLD "  Grid view of result:\n\n" RESET);
            displayMatrix(rmat,spSum.rows,spSum.cols);
            pausePrompt(); break;

        case 6:
            if(!m1){printf(YELLOW "  ⚠  Enter Matrix 1 first.\n" RESET);pausePrompt();break;}
            if(m1) memoryComparison(rows1,cols1,sp1.count);
            if(m2) memoryComparison(rows2,cols2,sp2.count);
            pausePrompt(); break;

        case 0:
            printf(CYAN BOLD
                "\n  ╔══════════════════════════════════════╗\n"
                "  ║  Thanks for using Sparse Matrix      ║\n"
                "  ║  Manager! Good luck on your project! ║\n"
                "  ║              ✨  Keep coding!  ✨    ║\n"
                "  ╚══════════════════════════════════════╝\n\n" RESET); break;

        default:
            printf(RED "  ✗  Invalid option. Try again!\n" RESET);
            pausePrompt();
        }
    } while(choice!=0);
    return 0;
}

/* ── Banner ─────────────────────────────────────────────────── */
void banner() {
    printf("\n");
    printf(CYAN   "  ╔══════════════════════════════════════════════════════╗\n" RESET);
    printf(CYAN   "  ║" RESET BOLD YELLOW "       ★   SPARSE  MATRIX  MANAGER   ★              " RESET CYAN "║\n" RESET);
    printf(CYAN   "  ║" RESET DIM  "       Data Structures Mini Project  ·  C Lang      " RESET CYAN "║\n" RESET);
    printf(CYAN   "  ╠══════════════════════════════════════════════════════╣\n" RESET);
    printf(CYAN   "  ║" RESET DIM  "  Store smart. Save memory. Understand matrices! 🧠  " RESET CYAN "║\n" RESET);
    printf(CYAN   "  ╚══════════════════════════════════════════════════════╝\n\n" RESET);
}

/* ── Menu ───────────────────────────────────────────────────── */
void showMenu() {
    printf(WHITE "  ┌──────────────────────────────────────────┐\n" RESET);
    printf(WHITE "  │" RESET BOLD "          W H A T   T O   D O ?          " RESET WHITE "│\n" RESET);
    printf(WHITE "  ├──────────────────────────────────────────┤\n" RESET);
    printf(WHITE "  │ " RESET BLUE    " [1]" RESET "  Enter Matrix 1                  " WHITE "│\n" RESET);
    printf(WHITE "  │ " RESET MAGENTA " [2]" RESET "  Enter Matrix 2                  " WHITE "│\n" RESET);
    printf(WHITE "  │ " RESET YELLOW  " [3]" RESET "  View  Original Matrix           " WHITE "│\n" RESET);
    printf(WHITE "  │ " RESET ORANGE  " [4]" RESET "  View  Sparse Representation     " WHITE "│\n" RESET);
    printf(WHITE "  │ " RESET TEAL    " [5]" RESET "  Add   Two Matrices              " WHITE "│\n" RESET);
    printf(WHITE "  │ " RESET GREEN   " [6]" RESET "  Compare Memory Usage            " WHITE "│\n" RESET);
    printf(WHITE "  │ " RESET RED     " [0]" RESET "  Exit                            " WHITE "│\n" RESET);
    printf(WHITE "  └──────────────────────────────────────────┘\n" RESET);
}

/* ── Section header ─────────────────────────────────────────── */
void sectionHeader(const char *title, const char *color) {
    printf("%s%s\n  ══════  %s  ══════\n%s\n", color, BOLD, title, RESET);
}

/* ── Pause ──────────────────────────────────────────────────── */
void pausePrompt() {
    printf(DIM "\n  [ Press ENTER to return to menu ]" RESET);
    while(getchar()!='\n');
    getchar();
}

/* ── Input matrix ───────────────────────────────────────────── */
void inputMatrix(int mat[][MAX_SIZE], int rows, int cols) {
    for(int i=0;i<rows;i++){
        for(int j=0;j<cols;j++){
            printf(WHITE "    mat[%d][%d] = " RESET, i, j);
            scanf("%d",&mat[i][j]);
        }
        printf("\n");
    }
}

/* ── Display matrix grid ────────────────────────────────────── */
void displayMatrix(int mat[][MAX_SIZE], int rows, int cols) {
    for(int i=0;i<rows;i++){
        printf("    " CYAN "│" RESET);
        for(int j=0;j<cols;j++){
            if(mat[i][j]==0) printf(DIM " %5d " RESET, mat[i][j]);
            else             printf(YELLOW BOLD " %5d " RESET, mat[i][j]);
        }
        printf(CYAN "│\n" RESET);
    }
    printf(DIM "\n    Tip: Zeros (dimmed) are skipped in sparse format!\n\n" RESET);
}

/* ── Convert to sparse ──────────────────────────────────────── */
SparseMatrix convertToSparse(int mat[][MAX_SIZE], int rows, int cols) {
    SparseMatrix sp; sp.rows=rows; sp.cols=cols; sp.count=0;
    for(int i=0;i<rows;i++)
        for(int j=0;j<cols;j++)
            if(mat[i][j]!=0){
                sp.data[sp.count].row=i;
                sp.data[sp.count].col=j;
                sp.data[sp.count].value=mat[i][j];
                sp.count++;
            }
    return sp;
}

/* ── Display sparse table ───────────────────────────────────── */
void displaySparse(SparseMatrix sp, const char *label) {
    int total = sp.rows * sp.cols;
    float sparsity = (float)(total - sp.count) / total * 100.0f;
    sectionHeader(label, ORANGE);

    printf(WHITE "  Size      : " RESET "%d × %d\n", sp.rows, sp.cols);
    printf(WHITE "  Total     : " RESET "%d elements\n", total);
    printf(GREEN "  Non-zero  : " RESET BOLD "%d" RESET "\n", sp.count);
    printf(DIM   "  Zeros     : %d\n" RESET, total - sp.count);
    printf(CYAN  "  Sparsity  : " RESET BOLD "%.1f%%  " RESET, sparsity);

    printf("[");
    int fill = (int)(sparsity / 5);
    for(int i=0;i<20;i++) printf("%s", i<fill ? CYAN "█" RESET : DIM "░" RESET);
    printf("]\n\n");

    printf(YELLOW "  ┌──────────┬──────────┬──────────┐\n" RESET);
    printf(YELLOW "  │" RESET BOLD "   Row    " RESET YELLOW "│" RESET BOLD "   Col    " RESET YELLOW "│" RESET BOLD "  Value   " RESET YELLOW "│\n" RESET);
    printf(YELLOW "  ├──────────┼──────────┼──────────┤\n" RESET);

    if(sp.count==0)
        printf(DIM "  │     (all elements are zero!)         │\n" RESET);

    for(int i=0;i<sp.count;i++)
        printf(YELLOW "  │" RESET "   %4d   " YELLOW "│" RESET "   %4d   "
               YELLOW "│" RESET GREEN BOLD "   %4d   " RESET YELLOW "│\n" RESET,
               sp.data[i].row, sp.data[i].col, sp.data[i].value);

    printf(YELLOW "  └──────────┴──────────┴──────────┘\n" RESET);
    printf(DIM "\n  ℹ  We only store non-zero values — zeros are simply ignored!\n\n" RESET);
}

/* ── Reconstruct ────────────────────────────────────────────── */
void reconstructMatrix(SparseMatrix sp, int mat[][MAX_SIZE]) {
    for(int i=0;i<sp.rows;i++) for(int j=0;j<sp.cols;j++) mat[i][j]=0;
    for(int k=0;k<sp.count;k++) mat[sp.data[k].row][sp.data[k].col]=sp.data[k].value;
}

/* ── Add sparse matrices ────────────────────────────────────── */
SparseMatrix addSparseMatrices(SparseMatrix A, SparseMatrix B) {
    SparseMatrix C;
    C.rows = A.rows;
    C.cols = A.cols;
    C.count = 0;
    
    int i = 0, j = 0;
    while (i < A.count && j < B.count) {
        if (A.data[i].row < B.data[j].row || 
           (A.data[i].row == B.data[j].row && A.data[i].col < B.data[j].col)) {
            C.data[C.count++] = A.data[i++];
        } else if (A.data[i].row > B.data[j].row || 
                  (A.data[i].row == B.data[j].row && A.data[i].col > B.data[j].col)) {
            C.data[C.count++] = B.data[j++];
        } else {
            int sum = A.data[i].value + B.data[j].value;
            if (sum != 0) {
                C.data[C.count] = A.data[i];
                C.data[C.count].value = sum;
                C.count++;
            }
            i++;
            j++;
        }
    }
    
    while (i < A.count) {
        C.data[C.count++] = A.data[i++];
    }
    while (j < B.count) {
        C.data[C.count++] = B.data[j++];
    }
    
    return C;
}

/* ── Memory comparison ──────────────────────────────────────── */
void memoryComparison(int rows, int cols, int nonZero) {
    int total     = rows * cols;
    int normalMem = total   * (int)sizeof(int);
    int sparseMem = nonZero * 3 * (int)sizeof(int) + 3*(int)sizeof(int);
    int saved     = normalMem - sparseMem;
    int winner    = (sparseMem < normalMem);

    sectionHeader("Memory Comparison", GREEN);

    printf(WHITE "  Matrix size      : " RESET "%d × %d  =  %d elements\n", rows, cols, total);
    printf(GREEN "  Non-zero values  : " RESET BOLD "%d\n" RESET, nonZero);
    printf(DIM   "  Zero values      : %d\n\n" RESET, total - nonZero);

    printf(BLUE  BOLD "  Normal  matrix   : " RESET BLUE "%d bytes" RESET
           DIM   "  (%d elements × 4 bytes)\n" RESET, normalMem, total);
    printf(CYAN  BOLD "  Sparse  matrix   : " RESET CYAN "%d bytes" RESET
           DIM   "  (%d non-zeros × 12 bytes + 12 meta)\n\n" RESET, sparseMem, nonZero);

    /* visual bars */
    int maxBar=32, sparBar=(int)((float)sparseMem/normalMem*maxBar);
    if(sparBar<1) sparBar=1;
    printf(BLUE  "  Normal  ["); for(int i=0;i<maxBar;i++) printf("█"); printf("]  %dB\n" RESET,normalMem);
    printf(CYAN  "  Sparse  [");
    for(int i=0;i<sparBar; i++) printf("█");
    for(int i=sparBar;i<maxBar;i++) printf(DIM "░" RESET CYAN);
    printf("]  %dB\n\n" RESET, sparseMem);

    if(winner) {
        printf(GREEN BOLD
            "  ╔════════════════════════════════════════════════════╗\n"
            "  ║  ✅  VERDICT: Sparse format is RECOMMENDED!        ║\n"
            "  ║                                                    ║\n"
            "  ║  Saves %4d bytes — that's %.0f%% less memory!      ║\n"
            "  ║  Worth it because %d out of %d elements are zero.  ║\n"
            "  ╚════════════════════════════════════════════════════╝\n\n" RESET,
            saved, (float)saved/normalMem*100.0f, total-nonZero, total);
    } else {
        printf(YELLOW BOLD
            "  ╔════════════════════════════════════════════════════╗\n"
            "  ║  ⚠   VERDICT: Sparse format NOT recommended here.  ║\n"
            "  ║                                                    ║\n"
            "  ║  Your matrix has too many non-zero values.         ║\n"
            "  ║  Sparse adds %4d extra bytes of overhead.          ║\n"
            "  ║                                                    ║\n"
            "  ║  Rule of thumb: sparse wins when zeros > 2/3 total ║\n"
            "  ╚════════════════════════════════════════════════════╝\n\n" RESET,
            -saved);
    }

    printf(DIM
        "  ──────────────────────────────────────────────────────\n"
        "  How it works: instead of storing all %d values, we\n"
        "  only keep the %d non-zeros as (row, col, value) triples.\n"
        "  Sparse format pays off only when zeros dominate!\n"
        "  ──────────────────────────────────────────────────────\n\n" RESET,
        total, nonZero);
}