#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <stdbool.h>
#include <string.h>
#include <err.h>
#include <time.h>
#include "takuzu.h"
#include "grid.h"
#include "parser.h"
#include "heuristics.h"
#include "generation.h"
#include "commonOperations.h"

/**
 * @brief Print a Takuzu grid to the specified file descriptor.
 *
 * This function prints the contents of a Takuzu grid to the given file descriptor,
 * with each cell separated by a space and each row ending with a newline character.
 *
 * @param g A pointer to the Takuzu grid to be printed.
 * @param fd The file descriptor where the grid is printed (e.g., stdout, stderr, or a file).
 */
void grid_print(t_grid *g, FILE *fd)
{
  for (int i = 0; i < g->size; i++)
  {
    for (int j = 0; j < g->size; j++)
    {
      fputc(g->grid[i * g->size + j], fd);
      fputc(' ', fd);
    }
    fputc('\n', fd);
  }
}

/**
 * @brief Allocate and initialize memory for a Takuzu grid.
 *
 * This function allocates memory for the grid array of the specified size and initializes
 * the size field in the Takuzu grid structure.
 *
 * @param grid A pointer to the Takuzu grid to be allocated and initialized.
 * @param size The size (number of rows/columns) of the grid.
 */
void grid_allocate(t_grid *grid, int size)
{
  grid_free(grid);
  grid->size = size;
  grid->grid = malloc(size * size * sizeof(char));
  if (grid->grid == NULL)
  {
    printf("Couldn't malloc t_grid\n");
    exit(EXIT_FAILURE);
  }
  for (size_t i = 0; i < size * size; i++)
  {
    grid->grid[i] = '_';
  }
}

/**
 * @brief Free the memory occupied by a Takuzu grid.
 *
 * This function frees the memory occupied by the grid array and sets the grid size to 0.
 *
 * @param grid A pointer to the Takuzu grid to be freed.
 */
void grid_free(t_grid *grid)
{
  if (grid->grid)
  {
    free(grid->grid);
  }
  grid->grid = NULL;
  grid->size = 0;
  free(grid->grid);
}

/**
 * @brief Copy the contents of one Takuzu grid to another.
 *
 * This function creates a new grid (destination) and copies the contents of
 * another grid (source) into it. The destination grid should be allocated
 * using the grid_allocate function before calling this function.
 *
 * @param gs A pointer to the source Takuzu grid.
 * @param gd A pointer to the destination Takuzu grid.
 */
void grid_copy(t_grid *gs, t_grid *gd)
{
  grid_allocate(gd, gs->size);
  for (int i = 0; i < gs->size; i++)
  {
    for (int j = 0; j < gs->size; j++)
    {
      set_cell(i, j, gd, get_cell(i, j, gs));
    }
  }
}

/**
 * @brief Check if the specified grid coordinates are within valid bounds.
 *
 * This function checks whether the given row (i) and column (j) indices
 * are within the valid bounds of the Takuzu grid (g). If any index is
 * out of bounds, an error message is printed, and the program exits.
 *
 * @param i The row index to be checked.
 * @param j The column index to be checked.
 * @param g A pointer to the Takuzu grid to check against.
 */
void check_dimension(int i, int j, t_grid *g)
{
  for (int dim = 0; dim < 2; dim++)
  {
    int k;
    (dim == 0) ? (k = i) : (k = j);
    if (k > g->size - 1 || k < 0)
    {
      fprintf(stderr, "Integer '%d' is not valid for grid of size %d\n",
              k, g->size);
      exit(EXIT_FAILURE);
    }
  }
}

/**
 * @brief Set the value of a cell in the Takuzu grid.
 *
 * This function sets the value of the cell at the specified row (i)
 * and column (j) indices in the Takuzu grid (g) to the specified character (c).
 * It first checks if the character is valid, and if not, an error message is
 * printed, and the program exits. It also checks if the indices are within
 * valid bounds using the check_dims function.
 *
 * @param i The row index of the cell.
 * @param j The column index of the cell.
 * @param g A pointer to the Takuzu grid.
 * @param c The character to set in the cell.
 */
void set_cell(int i, int j, t_grid *g, char c)
{
  if (!check_char(c))
  {
    fprintf(stderr, "Character '%c' is not valid \n", c);
    exit(EXIT_FAILURE);
  }
  // check_dimension(i, j, g);
  g->grid[i * g->size + j] = c;
  if (VERBOSE)
  {
    printf("(%d, %d) <- %c\n", i + 1, j + 1, c);
  }
}

/**
 * @brief Get the value of a cell in the Takuzu grid.
 *
 * This function retrieves the value of the cell at the specified row (i)
 * and column (j) indices in the Takuzu grid (g). It checks if the indices
 * are within valid bounds using the check_dimension function.
 *
 * @param i The row index of the cell.
 * @param j The column index of the cell.
 * @param g A pointer to the Takuzu grid.
 * @return The character value of the specified cell.
 */
char get_cell(int i, int j, t_grid *g)
{
  check_dimension(i, j, g);
  return g->grid[i * g->size + j];
}

/**
 * @brief Check if a Takuzu grid is consistent.
 *
 * A grid is consistent if:
 * 1. No two identical rows or columns exist.
 * 2. No more than two consecutive '0's or '1's appear in rows or columns.
 *
 * @param g A pointer to the Takuzu grid to check.
 * @return true if the grid is consistent, false otherwise.
 */
bool is_consistent(t_grid *g)
{
  for (int i = 0; i < g->size; i++)
  {
    // Check for identical rows and columns
    for (int j = i + 1; j < g->size; j++)
    {
      if (are_rows_equal(i, j, g) || are_columns_equal(i, j, g))
      {
        return false;
      }
    }

    // Check for too many consecutive same characters in rows and columns
    if (has_triple_in_row(i, g) || has_triple_in_column(i, g))
    {
      return false;
    }

    // Check for excessive '0' or '1' occurrences in rows and columns
    int row_0s = 0, row_1s = 0, col_0s = 0, col_1s = 0;

    for (int k = 0; k < g->size; k++)
    {
      (get_cell(i, k, g) == '0') ? row_0s++ : (0);
      (get_cell(i, k, g) == '1') ? row_1s++ : (0);
      (get_cell(k, i, g) == '0') ? col_0s++ : (0);
      (get_cell(k, i, g) == '1') ? col_1s++ : (0);
    }

    if (row_0s > (g->size / 2) || row_1s > (g->size / 2) ||
        col_0s > (g->size / 2) || col_1s > (g->size / 2))
    {
      return false;
    }
  }

  return true;
}

/**
 * @brief Check if each row and each column of a Takuzu grid contains an equal number of '0's and '1's.
 *
 * @param grid A pointer to the Takuzu grid to check.
 * @return true if each row and each column contains an equal number of '0's and '1's, false otherwise.
 */
bool is_equal_zeros_and_ones(t_grid *grid)
{
  int size = grid->size;

  // Check each row
  for (int i = 0; i < size; i++)
  {
    int count_zeros = 0;
    int count_ones = 0;

    // Count '0's and '1's in the row
    for (int j = 0; j < size; j++)
    {
      if (grid->grid[i * size + j] == '0')
      {
        count_zeros++;
      }
      else if (grid->grid[i * size + j] == '1')
      {
        count_ones++;
      }
    }

    if (count_zeros != count_ones)
    {
      return false; // Row does not contain an equal number of '0's and '1's
    }
  }

  // Check each column
  for (int j = 0; j < size; j++)
  {
    int count_zeros = 0;
    int count_ones = 0;

    // Count '0's and '1's in the column
    for (int i = 0; i < size; i++)
    {
      if (grid->grid[i * size + j] == '0')
      {
        count_zeros++;
      }
      else if (grid->grid[i * size + j] == '1')
      {
        count_ones++;
      }
    }

    if (count_zeros != count_ones)
    {
      return false; // Column does not contain an equal number of '0's and '1's
    }
  }

  return true; // Each row and each column contains an equal number of '0's and '1's
}

/**
 * @brief Check if a Takuzu grid is valid, meeting all constraints.
 *
 * A valid grid has no empty cells ('_'), is consistent (no identical lines/columns),
 * and each row and each column contains an equal number of '0's and '1's.
 *
 * @param grid A pointer to the Takuzu grid to check.
 * @return true if the grid is valid, false otherwise.
 */
bool is_valid(t_grid *grid)
{
  int size = grid->size;

  // Check if there are any empty cells ('_')
  for (int i = 0; i < size * size; i++)
  {
    if (grid->grid[i] == '_')
    {
      return false; // Grid has empty cells
    }
  }
  // Check if the grid is consistent (no identical lines/columns)
  return is_consistent(grid) && is_equal_zeros_and_ones(grid);
}
