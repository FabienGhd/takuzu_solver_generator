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
#include "backtracking.h"

bool unique = false;

/**
 * @brief Calculate the integer result of a given percentage of a number.
 *
 * This function takes a number and a percentage and calculates the result of
 * applying that percentage to the given number. The result is returned as an integer.
 * If the percentage is outside the valid range [0.0, 100.0], an error message is printed,
 * and the function returns EXIT_FAILURE.
 *
 * @param number The original number.
 * @param percentage The percentage to be applied.
 * @return The integer result of applying the percentage to the number, or EXIT_FAILURE on error.
 */
int calculate_percentage(int number, double percentage)
{
  if (percentage < 0.0 || percentage > 100.0)
  {
    // Check if the percentage is within a valid range
    fprintf(stderr, "Invalid percentage: %.2lf. Must be between 0.0 and 100.0.\n", percentage);
    return EXIT_FAILURE;
  }
  double result = (number * percentage) / 100.0;
  return (int)result;
}

/**
 * @brief Create an empty Takuzu grid of a specified size.
 *
 * This function dynamically allocates memory for a Takuzu grid of the specified size
 * and initializes it with underscores ('_'). If memory allocation fails, an error message
 * is printed, and the program exits with EXIT_FAILURE.
 *
 * @param size The size (number of rows/columns) of the grid.
 * @return A pointer to the dynamically allocated empty grid.
 */
t_grid *create_empty_grid(int size)
{
  t_grid *grid = (t_grid *)malloc(sizeof(t_grid));
  if (grid == NULL)
  {
    fprintf(stderr, "Memory allocation error for grid.\n");
    exit(EXIT_FAILURE);
  }

  grid->size = size;

  // Allocate memory for the grid array
  grid->grid = (char *)malloc(size * size * sizeof(char));
  if (grid->grid == NULL)
  {
    fprintf(stderr, "Memory allocation error for grid data.\n");
    grid_free(grid);
    exit(EXIT_FAILURE);
  }

  // Initialize the grid with underscores
  for (int i = 0; i < size * size; i++)
  {
    grid->grid[i] = '_';
  }


  return grid;
}

/**
 * @brief Check if a Takuzu grid has a solution.
 *
 * This function checks if a given Takuzu grid has a solution
 * by creating a copy of the grid and attempting to find a solution using
 * the grid_solver function in MODE_FIRST. The original grid remains unchanged.
 *
 * @param grid A pointer to the Takuzu grid to check.
 * @return true if the grid has a solution, false otherwise.
 */
bool has_solution(t_grid *grid)
{
  t_grid *copy_grid = create_empty_grid(grid->size);
  grid_copy(grid, copy_grid);
  bool result = grid_solver(copy_grid, MODE_FIRST) != NULL;
  grid_free(copy_grid);
  return result;
}

/**
 * @brief Generate a new Takuzu grid with at least one solution.
 *
 * This function generates a new Takuzu grid of the specified size with a target
 * percentage of filled cells. It ensures that the generated grid has at least
 * one solution by using the has_solution function. The generated grid is
 * printed to the standard output.
 *
 * @param grid A pointer to the Takuzu grid to be generated.
 * @param size The size (number of rows/columns) of the grid.
 * @param percentage The target percentage of filled cells.
 */
void generate_grid(t_grid *grid, int size, int percentage)
{
  int total_cases = size * size;
  int num_filled_cases = calculate_percentage(total_cases, percentage);

  if (num_filled_cases < 0)
  {
    // Invalid percentage
    fprintf(stderr, "Invalid percentage given\n");
    return;
  }

  // Ensure there's at least one filled cell for each value '0' and '1'
  grid_allocate(grid, size);

  // Initialize the grid with underscores
  for (int i = 0; i < total_cases; i++)
  {
    grid->grid[i] = '_';
  }

  srand((unsigned int)time(NULL));

  // Generate '0' and '1' in separate cells
  int zero_index = rand() % (total_cases);
  int one_index = (zero_index + (total_cases / 2)) % total_cases;

  grid->grid[zero_index] = '0';
  grid->grid[one_index] = '1';

  num_filled_cases -= 2; // Decrease the number of cases to fill

  int remaining_cells = total_cases - 2;

  while (num_filled_cases > 0 && remaining_cells > 0)
  {
    int random_index = rand() % (total_cases);

    if (grid->grid[random_index] == '_')
    {
      // Generate '0' or '1' randomly
      char random_char = (rand() % 2) == 0 ? '0' : '1';

      // Set the character
      grid->grid[random_index] = random_char;

      // Check for a solution
      if (has_solution(grid))
      {
        // Decrease the number of cases to fill
        num_filled_cases--;
        // Decrease the number of remaining cells
        remaining_cells--;
      }
      else
      {
        // If it's not unique, reset to underscore
        grid->grid[random_index] = '_';
      }
    }
  }
  grid_print(grid, stdout);
  grid_free(grid);
}
