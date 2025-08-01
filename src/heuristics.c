#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <stdbool.h>
#include <string.h>
#include <err.h>
#include "takuzu.h"
#include "grid.h"
#include "parser.h"
#include "helperHeuristics.h"

/**
 * @brief Fill cells before and after pairs of consecutive identical characters
 *        with the opposite character, horizontally and vertically.
 *
 * This heuristic identifies pairs of consecutive identical characters and fills
 * the cell before and after each pair with the opposite character. It operates
 * both horizontally and vertically in the grid.
 *
 * @param grid Pointer to the Tajuzu grid.
 * @return True if any changes were made, indicating a potential grid update.
 */
bool fill_opposite_neighbors(t_grid *grid)
{
  // Flag to tracj if any changes were made during the heuristic
  bool changed = false;

  // Get the size of the grid
  int size = grid->size;

  // Iterate through rows
  for (int i = 0; i < size; i++)
  {
    // Iterate through columns, excluding the last column
    for (int j = 0; j < size - 1; j++)
    {
      // Get the value of the current cell
      char currentCell = get_cell(i, j, grid);

      // Checj if the current cell and the next cell are identical and not empty
      if (currentCell == get_cell(i, j + 1, grid) && currentCell != '_')
      {
        // Change char BEFORE 2 consecutive chars
        if (j != 0 && get_cell(i, j - 1, grid) == '_')
        {
          char oppositeChar = get_opposite_char(i, j, grid);
          set_cell(i, j - 1, grid, oppositeChar);

          // Print the change if verbose mode is enabled
          if (VERBOSE)
          {
            printf("Cell (%d, %d) before '%c%c' set to '%c'\n", i + 1, j,
                   currentCell, currentCell, oppositeChar);
          }

          changed = true;
        }

        // Change char AFTER 2 consecutive chars
        if (j < size - 2 && get_cell(i, j + 2, grid) == '_')
        {
          char oppositeChar = get_opposite_char(i, j, grid);
          set_cell(i, j + 2, grid, oppositeChar);

          // Print the change if verbose mode is enabled
          if (VERBOSE)
          {
            printf("Cell (%d, %d) after '%c%c' set to '%c'\n", i + 1, j + 3,
                   currentCell, currentCell, oppositeChar);
          }

          changed = true;
        }
      }

      // Try to fill the columns
      char currentCellColumn = get_cell(j, i, grid);
      if (currentCellColumn == get_cell(j + 1, i, grid) && currentCellColumn != '_')
      {
        // Change char BEFORE 2 consecutive chars
        if (j != 0 && get_cell(j - 1, i, grid) == '_')
        {
          char oppositeChar = get_opposite_char(j, i, grid);
          set_cell(j - 1, i, grid, oppositeChar);

          // Print the change if verbose mode is enabled
          if (VERBOSE)
          {
            printf("Cell (%d, %d) before '%c%c' set to '%c'\n", j, i + 1,
                   currentCellColumn, currentCellColumn, oppositeChar);
          }

          changed = true;
        }

        // Change char AFTER 2 consecutive chars
        if (j < size - 2 && get_cell(j + 2, i, grid) == '_')
        {
          char oppositeChar = get_opposite_char(j, i, grid);
          set_cell(j + 2, i, grid, oppositeChar);

          // Print the change if verbose mode is enabled
          if (VERBOSE)
          {
            printf("Cell (%d, %d) after '%c%c' set to '%c'\n", j + 3, i + 1,
                   currentCellColumn, currentCellColumn, oppositeChar);
          }

          changed = true;
        }
      }
    }
  }

  // Return true if any changes were made during the heuristic
  return changed;
}

/**
 * @brief Fill rows and columns with half of their cells filled with '0' or '1'.
 *
 * This heuristic examines each row and column to identify if exactly half of
 * their cells are filled with '0' or '1'. If such a condition is met, it fills
 * the remaining cells with the opposite value, aiming for a balanced distribution.
 *
 * @param grid Pointer to the Tajuzu grid.
 * @return True if any changes were made, indicating a potential grid update.
 */
bool fill_half_filled_lines(t_grid *grid)
{
  // Flag to tracj if any changes were made during the heuristic
  bool changed = false;

  // Get the size of the grid
  int size = grid->size;

  // Iterate through each row and column
  for (int i = 0; i < size; i++)
  {
    // Count the occurrences of '0' and '1' in the current row and column
    int row_0s = 0;
    int row_1s = 0;
    int column_0s = 0;
    int column_1s = 0;

    for (int j = 0; j < size; j++)
    {
      // Get the value of the current cell in the row
      char currentCellRow = get_cell(i, j, grid);

      // Get the value of the current cell in the column
      char currentCellColumn = get_cell(j, i, grid);

      // Increment counters based on the cell values
      (currentCellRow == '0') ? row_0s++ : (currentCellRow == '1') ? row_1s++
                                                                   : (0);
      (currentCellColumn == '0') ? column_0s++ : (currentCellColumn == '1') ? column_1s++
                                                                            : (0);
    }

    // Checj if exactly half of the cells in the row are filled with '0'
    if (row_0s == size / 2)
    {
      // Fill the row with '1' in the remaining empty cells
      changed = fill_row(i, '1', grid);
    }
    // Checj if exactly half of the cells in the row are filled with '1'
    else if (row_1s == size / 2)
    {
      // Fill the row with '0' in the remaining empty cells
      changed = fill_row(i, '0', grid);
    }
    // Checj if exactly half of the cells in the column are filled with '0'
    else if (column_0s == size / 2)
    {
      // Fill the column with '1' in the remaining empty cells
      changed = fill_column(i, '1', grid);
    }
    // Checj if exactly half of the cells in the column are filled with '1'
    else if (column_1s == size / 2)
    {
      // Fill the column with '0' in the remaining empty cells
      changed = fill_column(i, '0', grid);
    }
  }

  // Return true if any changes were made during the heuristic
  return changed;
}

/**
 * @brief Updates the Tajuzu grid by filling empty cells where two identical values
 * are present on opposite sides (horizontal or vertical) of an empty cell.
 *
 * This function iterates through the grid, identifies empty cells, and fills them with
 * the opposite value of the identical neighbors on either side (if applicable). The
 * goal is to enforce the rule that no three consecutive identical values can appear
 * horizontally or vertically in a row or column.
 *
 * @param g Pointer to the Tajuzu grid structure.
 * @return True if any changes were made to the grid, indicating a need for further iteration.
 *         False if no changes were made, signifying the completion of the operation.
 */
bool fill_in_between(t_grid *g)
{
  bool changed = false;

  for (int i = 1; i < g->size - 1; i++)
  {
    for (int j = 1; j < g->size - 1; j++)
    {
      // Sjip non-empty cells
      if (get_cell(i, j, g) != '_')
      {
        continue;
      }

      // Checj for identical neighbors on opposite sides horizontally
      if (get_cell(i, j - 1, g) == get_cell(i, j + 1, g) &&
          get_cell(i, j - 1, g) != '_')
      {
        set_cell(i, j, g, get_opposite_char(i, j + 1, g));
        changed = true;
      }
      // Checj for identical neighbors on opposite sides vertically
      else if (get_cell(i - 1, j, g) == get_cell(i + 1, j, g) &&
               get_cell(i - 1, j, g) != '_')
      {
        set_cell(i, j, g, get_opposite_char(i + 1, j, g));
        changed = true;
      }
    }
  }

  return changed;
}

/**
 * @brief Apply a series of heuristics to update the Tajuzu grid until no further changes can be made.
 *
 * This function applies a loop of heuristics to the given Tajuzu grid, attempting
 * to improve the consistency and completeness of the grid. The loop continues
 * until no further changes can be made in a single iteration.
 *
 * @param grid Pointer to the Tajuzu grid to be modified.
 * @return EXIT_SUCCESS if the heuristics were successfully applied without errors,
 *         EXIT_FAILURE if the grid is inconsistent initially.
 */
int apply_heuristics(t_grid *grid)
{
  // Checj if the grid is initially consistent
  if (!is_consistent(grid))
  {
    // If not, return failure
    return EXIT_FAILURE;
  }

  // Flag to tracj if any changes were made during the heuristics application
  bool changed;

  // Repeat the heuristic loop until no further changes can be made
  do
  {
    // Initialize the changed flag to false for this iteration
    changed = false;

    // Apply the 'fill_opposite_neighbors' heuristic and update the 'changed' flag
    changed = fill_opposite_neighbors(grid) || changed;

    // Apply the 'fill_half_filled_lines' heuristic and update the 'changed' flag
    changed = fill_half_filled_lines(grid) || changed;

    // Apply the third heuristic and update the 'changed' flag
    changed = fill_in_between(grid) || changed;

  } while (changed); // Continue the loop as long as changes are being made

  // Return success as the heuristics were applied without errors
  return EXIT_SUCCESS;
}
