/*------------------------------------------------------
* Filename: 8_Queens
* Description: Find A solution for the 8 queend puzzle
* Author: Amit Havakuk & Benaya Yesha'ayahu Halevi
-------------------------------------------------------*/

#include <stdio.h>
#include <stdlib.h>

#define EMPTY '0'
#define QUEEN '1'

/*------------------------------------------------------
* Function Name - print_board - print the chess board
*
* Parameters –  board - the board we want to print
*               size - the size of the board
*
* Return Values - no return value, the function only prints
*
* Author - Amit Havakuk & Benaya Yesha'ayahu Halevi
-------------------------------------------------------*/
void print_board(char **board, int size){
    for(int i =0; i < size; ++i){
        for(int j = 0; j < size; ++j){
            printf("%c  ", board[i][j]);
        }
        printf("\n");
    }
}

/*------------------------------------------------------
* Function Name - is_threatened - check if specifiec square is threatened by a queen
*
* Parameters –  board - the board
                size - the size of the board
                x - the row of the square
                y - the column of the square
*
* Return Values - no return value, the function only prints
*
* Author - Amit Havakuk & Benaya Yesha'ayahu Halevi
-------------------------------------------------------*/
int is_threatened(char **board, int size, int x, int y){
    for(int i = 0; i < size; ++i){
        for(int j = 0; j < size; ++j){
            // If the square is both queen and found in the same row/column/diagonal of our square, so it is threatened
            if(board[i][j] == QUEEN && (abs(y - j) == abs(x - i) || y == j || x == i))
                return 1;
        }
    }

    // The square is not threatened
    return 0;
}

/*------------------------------------------------------
* Function Name - queens_puzzle - solve the queen puzzle
*
* Parameters –  board - the board which will get the solution
*               size - the size of the board
*
* Return Values - the function return 1 if it solves the puzzle and 0 else
*
* Author - Amit Havakuk & Benaya Yesha'ayahu Halevi
-------------------------------------------------------*/
int queens_puzzle(char **board, int size){
    static int queens = 0;
    // If the puzzle has solved; end condition
    if(queens == size)
        return 1;
    for(int i = 0; i < size; ++i){
        if(!is_threatened (board, size, queens, i)){
            board[queens][i] = QUEEN;
            ++queens;

            // Successfully place a queen in the line, trying the next line
            if(queens_puzzle(board, size))
                return 1;
            
            // Trying the next place in the line
            --queens;
            board[queens][i] = EMPTY;
        }
    }
    return 0;
}

int main(){
    int size = 0, is_solved = 0;

    // Get the size from the user
    printf("Enter the size of the board: ");
    scanf("%d", &size);

    // Allocate the memory for the board
    char **board = malloc(sizeof(char*) * size);
    if(board == NULL){
        printf("The memory allocation has faild!");
        return -1;
    }

    for(int i = 0; i < size; ++i){
        *(board + i) = malloc(sizeof(char*) * size);
        if(*(board + i) == NULL){
            for(int j = i - 1; j >= 0; --j)
                free (*(board + j));
            free(board);
            printf("The memory allocation has faild!");
            return -1;
        }
    }

    // Reset the board
    for(int i =0; i < size; ++i){
        for(int j = 0; j < size; ++j){
            board[i][j] = EMPTY;
        }
    }

    // Solve the puzzle
    is_solved = queens_puzzle(board, size);

    // Print the solution
    if(is_solved)
        print_board(board, size);
    
    else
        printf("There is no solution for the requested size!");

    // Free the allocated memory    
    for(int i = 0; i < size; ++i){
        free (*(board + i));
    }
    free (board);

    return 0;
}