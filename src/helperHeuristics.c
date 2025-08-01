#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <stdbool.h>
#include <string.h>
#include <err.h>
#include "takuzu.h"
#include "grid.h"
#include "parser.h"

/**
 * @brief Fill a specified column in the Takuzu grid with the given character.
 *
 * @param column The index of the column to fill (0-based).
 * @param character The character to fill the column with ('0' or '1').
 * @param grid A pointer to the Takuzu grid.
 * @return true if the column was filled, false otherwise.
 */
bool fill_column(int column, char character, t_grid *grid)
{
  bool filled = false;

  // Iterate through each row in the column
  for (int row = 0; row < grid->size; row++)
  {
    // If the cell is empty ('_'), set it to the specified character
    if (get_cell(row, column, grid) == '_')
    {
      set_cell(row, column, grid, character);
      filled = true;
    }
  }

  // Display a message if VERBOSE is enabled
  if (VERBOSE)
  {
    printf("Column %d filled with %c%s\n", column + 1, character, (filled ? "s" : ""));
  }

  return filled;
}

/**
 * @brief Fill a specified row in the Takuzu grid with the given character.
 *
 * @param row The index of the row to fill (0-based).
 * @param character The character to fill the row with ('0' or '1').
 * @param grid A pointer to the Takuzu grid.
 * @return true if the row was filled, false otherwise.
 */
bool fill_row(int row, char character, t_grid *grid)
{
  bool filled = false;

  // Iterate through each column in the row
  for (int column = 0; column < grid->size; column++)
  {
    // If the cell is empty ('_'), set it to the specified character
    if (get_cell(row, column, grid) == '_')
    {
      set_cell(row, column, grid, character);
      filled = true;
    }
  }

  // Display a message if VERBOSE is enabled
  if (VERBOSE)
  {
    printf("Row %d filled with %c%s\n", row + 1, character, (filled ? "s" : ""));
  }

  return filled;
}

/**
 * @brief Get the opposite character of the one present in a given cell of the Takuzu grid.
 *
 * @param i The row index of the cell.
 * @param j The column index of the cell.
 * @param g A pointer to the Takuzu grid.
 * @return The opposite character ('0' if '1' and vice versa).
 */
char get_opposite_char(int i, int j, t_grid *g)
{

  char cellValue = get_cell(i, j, g);

  // Ensure the cell value is either '0' or '1'
  if (cellValue != '0' && cellValue != '1')
  {
    fprintf(stderr, "Error: Can't get the opposite char from '%c'\n", cellValue);
    exit(EXIT_FAILURE);
  }

  // Return the opposite character
  return (cellValue == '0') ? '1' : '0';
}
