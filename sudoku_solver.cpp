/*
Create a program that solves Sudoku puzzles automatically. 
The program should take an input grid representing an unsolved Sudoku puzzle and 
use an algorithm to fill in the missing numbers.
It should use backtracking or other suitable techniques to explore possible solutions 
and find the correct arrangement of numbers for the puzzle. 
Once solved, the program should display the completed Sudoku grid
*/


#include <iostream>
using namespace std;

const int SIZE = 9;

// Function to print the Sudoku grid
void printGrid(int grid[SIZE][SIZE])
{
    cout << "\nSolved Sudoku:\n\n";

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            cout << grid[i][j] << " ";
        }
        cout << endl;
    }
}

// Check if placing num is safe
bool isSafe(int grid[SIZE][SIZE], int row, int col, int num)
{
    // Check row
    for (int x = 0; x < SIZE; x++)
    {
        if (grid[row][x] == num)
            return false;
    }

    // Check column
    for (int x = 0; x < SIZE; x++)
    {
        if (grid[x][col] == num)
            return false;
    }

    // Check 3x3 box
    int startRow = row - row % 3;
    int startCol = col - col % 3;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (grid[startRow + i][startCol + j] == num)
                return false;
        }
    }

    return true;
}

// Solve Sudoku using Backtracking
bool solveSudoku(int grid[SIZE][SIZE])
{
    int row, col;
    bool emptyFound = false;

    // Find an empty cell
    for (row = 0; row < SIZE; row++)
    {
        for (col = 0; col < SIZE; col++)
        {
            if (grid[row][col] == 0)
            {
                emptyFound = true;
                goto FOUND;
            }
        }
    }

FOUND:

    // No empty cell means Sudoku is solved
    if (!emptyFound)
        return true;

    // Try numbers 1 to 9
    for (int num = 1; num <= 9; num++)
    {
        if (isSafe(grid, row, col, num))
        {
            grid[row][col] = num;

            if (solveSudoku(grid))
                return true;

            // Backtrack
            grid[row][col] = 0;
        }
    }

    return false;
}

int main()
{
    int grid[SIZE][SIZE];

    cout << "Enter the Sudoku Puzzle (Use 0 for empty cells):\n";

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            cin >> grid[i][j];
        }
    }

    if (solveSudoku(grid))
    {
        printGrid(grid);
    }
    else
    {
        cout << "\nNo Solution Exists!" << endl;
    }

    return 0;
}