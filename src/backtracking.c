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
#include "backtracking.h"
#include "helperHeuristics.h"
#include "heuristics.h"
#include "commonOperations.h"

/**
 * @brief Gets a random empty cell in the Takuzu grid.
 *
 * @param grid A pointer to the Takuzu grid.
 * @return A choice_t structure representing the random empty cell.
 */
choice_t get_random_empty_cell(t_grid *grid)
{
  choice_t randomChoice;

  // Seed the random number generator
  srand(time(NULL));

  do
  {
    randomChoice.row = rand_int(grid->size);
    randomChoice.column = rand_int(grid->size);
    randomChoice.choice = get_cell(randomChoice.row, randomChoice.column, grid);
  } while (randomChoice.choice != '_');

  return randomChoice;
}

/**
 * @brief Print the details of a choice made for the Takuzu grid.
 *
 * This function prints the row, column, and choice information for a given choice.
 *
 * @param c The choice_t structure representing the choice made.
 */
void grid_choice_print(const choice_t c)
{
  printf("Choice made: (%d, %d) <- %c\n", c.row, c.column, c.choice);
}

/**
 * @brief Apply a choice to the Takuzu grid.
 *
 * This function applies the specified choice to the Takuzu grid by setting the
 * corresponding cell to the chosen value. If VERBOSE is enabled, it also prints
 * the details of the applied choice using grid_choice_print.
 *
 * @param g Pointer to the Takuzu grid to be modified.
 * @param choice The choice to be applied, including row, column, and value.
 */
void grid_choice_apply(t_grid *g, const choice_t choice)
{
  // If VERBOSE is enabled, print the details of the applied choice
  if (VERBOSE)
  {
    grid_choice_print(choice);
  }

  // Set the chosen value in the specified cell of the Takuzu grid
  set_cell(choice.row, choice.column, g, choice.choice);
}

/**
 * @brief Chooses a cell for the next move in the Takuzu grid.
 *
 * This function employs heuristics to make an intelligent choice of the next cell to play.
 * It first checks if the grid is already filled, and if so, it prints a message and returns false,
 * indicating that no choice is possible. The function then attempts to find a row or column that
 * has almost all 0s or all 1s, indicating an opportunity to complete a line. If such a row or column
 * is found, it chooses the next cell to play to complete the line. If no such row or column is found,
 * the function randomly selects an empty cell on the grid as a fallback option.
 *
 * @param grid A pointer to the Takuzu grid.
 * @param choice A pointer to the choice_t structure to store the chosen cell.
 * @return true if a valid choice is made, false otherwise.
 */
bool grid_choice(t_grid *grid, choice_t *choice)
{
  // Seed the random number generator
  srand(time(NULL));

  // Check if the grid is already filled
  if (is_valid(grid))
  {
    printf("No choice possible, grid is filled\n");
    return false;
  }

  // Try to find a row/col that has almost all 0s or all 1s
  for (int missingCount = 1; missingCount < 3; missingCount++)
  {
    for (int index = 0; index < grid->size; index++)
    {
      int count0sInRow = count_occurrences(index, true, '0', grid);
      int count1sInRow = count_occurrences(index, true, '1', grid);
      int count0sInCol = count_occurrences(index, false, '0', grid);
      int count1sInCol = count_occurrences(index, false, '1', grid);

      // Choose a cell if the conditions are met
      if (count0sInRow == grid->size / 2 - missingCount)
      {
        choice->row = index;
        choice->column = find_first_empty_in_row(index, grid);
        choice->choice = '0';
        return true;
      }
      if (count1sInRow == grid->size / 2 - missingCount)
      {
        choice->row = index;
        choice->column = find_first_empty_in_row(index, grid);
        choice->choice = '1';
        return true;
      }
      if (count0sInCol == grid->size / 2 - missingCount)
      {
        choice->row = find_first_empty_in_col(index, grid);
        choice->column = index;
        choice->choice = '0';
        return true;
      }
      if (count1sInCol == grid->size / 2 - missingCount)
      {
        choice->row = find_first_empty_in_col(index, grid);
        choice->column = index;
        choice->choice = '1';
        return true;
      }
    }
  }

  // Guess a random empty cell
  choice_t randomCell = get_random_empty_cell(grid);
  choice->row = randomCell.row;
  choice->column = randomCell.column;
  choice->choice = (rand_int(2) == 0) ? '0' : '1';
  return true;
}

/**
 * @brief Recursive function to solve a Takuzu grid using heuristics and backtracking.
 *
 * This function attempts to solve the given Takuzu grid recursively. It applies heuristics
 * to make choices and backtracks if necessary. The solved grid or the first solution found
 * (based on the specified mode) is stored in the 'sol' grid.
 *
 * @param g Pointer to the Takuzu grid to be solved.
 * @param mode The solving mode (MODE_FIRST or MODE_ALL).
 * @param sol Pointer to the grid to store the solved result (for MODE_FIRST).
 * @param i Pointer to an integer representing the solution count.
 * @param log Boolean indicating whether to log solutions.
 */
void grid_solver_rec(t_grid *g, const mode_t mode, t_grid *sol, int *i, bool log)
{
  // Check if the maximum number of solutions (1 for MODE_FIRST) is reached
  if (mode == MODE_FIRST && *i == 1)
  {
    return;
  }

  // Apply heuristics to the grid and check consistency
  if (apply_heuristics(g) == EXIT_FAILURE || !is_consistent(g))
  {
    return;
  }

  // Check if the grid is valid (fully filled)
  if (is_valid(g))
  {
    // Increment the solution count
    *i = *i + 1;

    // Log the solution if required
    if (log && GENERATOR == 0)
    {
      fprintf(conf.output_file, "Solution %d:\n", *i);
      grid_print(g, conf.output_file);
    }

    // Store the first solution if in MODE_FIRST
    if (mode == MODE_FIRST && *i == 1)
    {
      grid_copy(g, sol);
    }

    return;
  }

  // Display a message if heuristics alone are not sufficient
  if (VERBOSE)
  {
    printf("Heuristics are not sufficient to solve grid, let's use BACKTRACKING!\n");
  }

  // Initialize choice structure and a new grid for backtracking
  choice_t choice = {'_', -1, -1};
  t_grid newGrid = {.size = 0, .grid = NULL};

  // Attempt to make a choice using grid_choice function
  if (!grid_choice(g, &choice))
  {
    return;
  }

  // Copy the original grid and apply the chosen value
  grid_copy(g, &newGrid);
  grid_choice_apply(&newGrid, choice);

  // Recursively call the solver for the modified grid
  grid_solver_rec(&newGrid, mode, sol, i, log);

  // Switch the choice value (0 to 1 or 1 to 0)
  choice.choice = (choice.choice == '0') ? ('1') : ('0');

  // Copy the original grid again and apply the modified choice
  grid_copy(g, &newGrid);
  grid_choice_apply(&newGrid, choice);

  // Recursively call the solver for the second choice
  grid_solver_rec(&newGrid, mode, sol, i, log);

  // Free the memory allocated for the new grid
  grid_free(&newGrid);
}

/**
 * @brief Solve a Takuzu grid based on the specified mode.
 *
 * This function attempts to solve the given Takuzu grid using recursive solving
 * (grid_solver_rec). The mode determines whether to find the first solution or all solutions.
 * The function uses a static variable 'sol' to store the first solution when in MODE_FIRST.
 * The number of solutions found is stored in 'solution_count'.
 *
 * @param g Pointer to the Takuzu grid to be solved.
 * @param mode The solving mode (MODE_FIRST or MODE_ALL).
 * @return A pointer to the solved grid (for MODE_FIRST) or NULL (for MODE_ALL).
 */
t_grid *grid_solver(t_grid *g, const mode_t mode)
{
  int solution_count = 0; // Variable to store the number of solutions found
  static t_grid sol;      // Static variable to store the first solution when in MODE_FIRST

  // If the mode is MODE_ALL, solve the grid without logging solutions
  if (mode == MODE_ALL)
  {
    grid_solver_rec(g, mode, &sol, &solution_count, false);
    fprintf(conf.output_file, "Number of solutions: %d\n", solution_count);
  }

  // Reset the solution count for the next solving attempt
  solution_count = 0;

  // Solve the grid with logging solutions
  grid_solver_rec(g, mode, &sol, &solution_count, true);

  // If no solutions are found, print a message and return NULL
  if (solution_count == 0)
  {
    if (VERBOSE)
    {
      fprintf(stdout, "\nGRID HAS NO SOLUTION!\n");
    }
    return NULL;
  }

  // If in MODE_FIRST, return a pointer to the first solution
  if (mode == MODE_FIRST)
  {
    return &sol;
  }

  // Print the number of solutions found for MODE_ALL
  COLOR_GRID_SOLVED;
  printf("\nNumber of solutions found: %d\n", solution_count);
  COLOR_RESET;

  return NULL;
}