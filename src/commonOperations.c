#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <stdbool.h>
#include <string.h>
#include <err.h>
#include <time.h>
#include <assert.h>
#include "takuzu.h"
#include "grid.h"
#include "parser.h"
#include "heuristics.h"
#include "generation.h"
#include "backtracking.h"

/**
 * @brief Check if a character is a valid Takuzu grid symbol ('0', '1', or '_').
 *
 * This function returns true if the input character is one of the valid symbols
 * used in a Takuzu grid ('0', '1', or '_'), and false otherwise.
 *
 * @param c The character to be checked.
 * @return true if the character is a valid Takuzu grid symbol, false otherwise.
 */
bool check_char(const char c)
{
  return c == '0' || c == '1' || c == '_';
}

/**
 * @brief Set the operational mode based on command-line arguments.
 *
 * This function parses the command-line arguments to determine the operational mode
 * of the Takuzu program (either GENERATOR mode, or SOLVER mode). It sets
 * the appropriate flags in the configuration structure and prints mode-related messages.
 *
 * @param argc The number of command-line arguments.
 * @param argv An array of command-line argument strings.
 */
void set_mode(int argc, char *argv[])
{
  for (int i = 1; i < argc; i++)
  {
    if (strncmp(argv[i], "-g", 2) == 0 || strcmp(argv[i], "--generate") == 0)
    {
      conf.generator_mode = true;
      printf("You are in GENERATOR mode.\n");
      break; // found -g, no need to continue searching
    }
  }
  if (!conf.generator_mode)
  {
    conf.solver_mode = true;
    printf("You are in SOLVER mode.\n");
  }
}

/**
 * @brief Print information about the consistency and validity of the starting grid.
 *
 * This function prints information about whether the starting grid, given as input,
 * is consistent and valid according to Takuzu rules.
 *
 * @param grid Pointer to the Takuzu grid.
 */
void print_grid_info(t_grid *grid)
{
  printf("Is the starting grid consistent (in file)? %s\n", (is_consistent(grid) ? "Yes" : "No"));
  printf("Is the starting grid valid (in file)? %s\n\n", (is_valid(grid) ? "Yes" : "No"));
}

/**
 * @brief Checks if a specific row in the Takuzu grid contains three consecutive identical values.
 *
 * This function iterates through the specified row and checks for a sequence of three
 * consecutive identical values. If such a sequence is found, the function returns true,
 * indicating the presence of a triple.
 *
 * @param row Row index to be checked.
 * @param g Pointer to the Takuzu grid structure.
 * @return True if the row contains a triple, false otherwise.
 */
bool has_triple_in_row(int row, t_grid *g)
{
  for (int k = 2; k < g->size; k++)
  {
    char currentCell = get_cell(row, k, g);
    if (currentCell != '_')
    {
      if (currentCell == get_cell(row, k - 1, g) &&
          currentCell == get_cell(row, k - 2, g))
      {
        return true;
      }
    }
  }
  return false;
}

/**
 * @brief Checks if a specific column in the Takuzu grid contains three consecutive identical values.
 *
 * This function iterates through the specified column and checks for a sequence of three
 * consecutive identical values. If such a sequence is found, the function returns true,
 * indicating the presence of a triple.
 *
 * @param col Column index to be checked.
 * @param g Pointer to the Takuzu grid structure.
 * @return True if the column contains a triple, false otherwise.
 */
bool has_triple_in_column(int col, t_grid *g)
{
  for (int k = 2; k < g->size; k++)
  {
    char currentCell = get_cell(k, col, g);
    if (currentCell != '_')
    {
      if (currentCell == get_cell(k - 1, col, g) &&
          currentCell == get_cell(k - 2, col, g))
      {
        return true;
      }
    }
  }
  return false;
}

/**
 * @brief Checks if two specified rows in the Takuzu grid are equal.
 *
 * This function compares the cells in the specified rows and checks if they are equal
 * and non-empty ('0' or '1'). If the rows are equal and non-empty, the function returns true.
 *
 * @param row1 Index of the first row to be compared.
 * @param row2 Index of the second row to be compared.
 * @param g Pointer to the Takuzu grid structure.
 * @return True if the rows are equal and non-empty, false otherwise.
 */
bool are_rows_equal(int row1, int row2, t_grid *g)
{
  for (int k = 0; k < g->size; k++)
  {
    char cellRow1 = get_cell(row1, k, g);
    char cellRow2 = get_cell(row2, k, g);

    if (cellRow1 != cellRow2 || cellRow1 == '_')
    {
      return false;
    }
  }
  return true;
}

/**
 * @brief Checks if two specified columns in the Takuzu grid are equal.
 *
 * This function compares the cells in the specified columns and checks if they are equal
 * and non-empty ('0' or '1'). If the columns are equal and non-empty, the function returns true.
 *
 * @param col1 Index of the first column to be compared.
 * @param col2 Index of the second column to be compared.
 * @param g Pointer to the Takuzu grid structure.
 * @return True if the columns are equal and non-empty, false otherwise.
 */
bool are_columns_equal(int col1, int col2, t_grid *g)
{
  for (int k = 0; k < g->size; k++)
  {
    char cellCol1 = get_cell(k, col1, g);
    char cellCol2 = get_cell(k, col2, g);

    if (cellCol1 != cellCol2 || cellCol1 == '_')
    {
      return false;
    }
  }
  return true;
}

/**
 * @brief Gets the index of the first empty cell in a specific row of the Takuzu grid.
 *
 * @param row The index of the row.
 * @param g Pointer to the Takuzu grid structure.
 * @return The index of the first empty cell, or -1 if no empty cell is found.
 */
int find_first_empty_in_row(int row, t_grid *g)
{
  int col = 0;
  do
  {
    if (get_cell(row, col, g) == '_')
    {
      return col;
    }
    col++;
  } while (col < g->size);
  return -1;
}

/**
 * @brief Gets the index of the first empty cell in a specific column of the Takuzu grid.
 *
 * @param col The index of the column.
 * @param g Pointer to the Takuzu grid structure.
 * @return The index of the first empty cell, or -1 if no empty cell is found.
 */
int find_first_empty_in_col(int col, t_grid *g)
{
  int row = 0;
  do
  {
    if (get_cell(row, col, g) == '_')
    {
      return row;
    }
    row++;
  } while (row < g->size);
  return -1;
}

// Function to generate a random integer in the range [0, max)
int rand_int(int max)
{
  return rand() % max;
}

/**
 * @brief Counts the occurrences of 0s and 1s in a given row or column of the grid.
 *
 * @param index The row or column index.
 * @param isRow Flag indicating whether to count in a row (true) or column (false).
 * @param value The value ('0' or '1') to count.
 * @param grid A pointer to the Takuzu grid.
 * @return The count of occurrences.
 */
int count_occurrences(int index, bool isRow, char value, t_grid *grid)
{
  int count = 0;
  for (int k = 0; k < grid->size; k++)
  {
    if (isRow)
      count += (get_cell(index, k, grid) == value);
    else
      count += (get_cell(k, index, grid) == value);
  }
  return count;
}
