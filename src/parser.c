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

/**
 * @brief Parse the input grid file and populate the provided grid structure.
 *
 * @param grid A pointer to the grid structure to be populated.
 * @param filename The name of the input file.
 */
void file_parser(t_grid *grid, char *filename)
{
  // Open the input file
  FILE *file = fopen(filename, "r");
  if (file == NULL)
  {
    perror("Failed to open file");
    exit(EXIT_FAILURE);
  }

  int row = 0;
  int column = 0;
  int c; // Temporary character storage

  grid->size = 0;                 // Initialize grid size with 0
  char tmpLineBuf[MAX_GRID_SIZE]; // Temporary buffer to store a line

  while ((c = fgetc(file)) != EOF)
  {
    if (c == '\n')
    {
      // Check if it's the first line in order to set grid size
      if (grid->size == 0)
      {
        grid_free(grid);
        grid->size = column; // Set the size if not set yet
        grid_allocate(grid, grid->size);
        memcpy(grid->grid, tmpLineBuf, grid->size);
      }
      // Check if the column count matches the grid size
      else if (column != 0 && grid->size != column)
      {
        fprintf(stderr, "Error: Expected %d columns, got %d columns on line %d\n", grid->size, column, row);
        grid_free(grid);
        exit(EXIT_FAILURE);
      }
      row++;
      column = 0;
    }
    else if (c == '0' || c == '1' || c == '_')
    {
      // Checking row and column within expected bounds to prevent overflow
      int max_dim = grid->size == 0 ? MAX_GRID_SIZE : grid->size;
      if (row >= max_dim || column > max_dim)
      {
        printf("Too many characters in takuzu, expected at most grid->size * grid->size");
        exit(EXIT_FAILURE);
      }
      // If first row, then fill tmpLineBuf, otherwise fill grid->grid
      (grid->size == 0 ? tmpLineBuf : grid->grid)[row * grid->size + column] = c;
      column++;
    }
    else if (c == ' ' || c == '\t')
    {
      // Ignore whitespace
    }
    else if (c == '#')
    {
      // Ignore comments
      while ((c = fgetc(file)) != EOF && c != '\n')
        ;
      if (column > 0)
      {
        row++;
      }
      column = 0;
    }
    else
    {
      fprintf(stderr, "Error: Invalid character '%c' on line %d, column %d\n", c, row, column);
      grid_free(grid);
      exit(EXIT_FAILURE);
    }
  }

  if (grid->size == 0)
  {
    fprintf(stderr, "Error: No grid data found in the file.\n");
    grid_free(grid);
    exit(EXIT_FAILURE);
  }

  // Check if all rows have been read
  if (row < grid->size - 1)
  {
    fprintf(stderr, "takuzu: error: '%s': grid has %d missing lines!\n", filename, grid->size - row - 1);
    grid_free(grid);
    exit(EXIT_FAILURE);
  }

  // Check if the last row has the correct number of columns
  if (column != 0 && grid->size != column)
  {
    fprintf(stderr, "Error: Expected %d columns, got %d columns on line %d\n", grid->size, column, row);
    grid_free(grid);
    exit(EXIT_FAILURE);
  }
  printf("Successfully parsed grid of size %dx%d:\n", grid->size, grid->size);
  printf("\n");
  grid_print(grid, stdout); // Print the grid
  fclose(file);
}

/**
 * @brief Print the contents of a file to the standard output.
 *
 * @param filename The name of the file to be printed.
 * @return 0 if successful, 1 if the file cannot be opened.
 */
int print_file(char *filename)
{
  // Open the file for reading
  FILE *fptr = fopen(filename, "r");

  // Check if the file was successfully opened
  if (fptr == NULL)
  {
    fprintf(stderr, "Cannot open file '%s'\n", filename);
    return 1; // Return 1 to indicate failure
  }

  // Read and print each character in the file until the end of file (EOF) is reached
  char c = fgetc(fptr);
  while (c != EOF)
  {
    printf("%c", c);
    c = fgetc(fptr);
  }

  // Close the file
  fclose(fptr);

  // Print a newline for a cleaner output
  printf("\n");

  return 0; // Return 0 to indicate success
}
