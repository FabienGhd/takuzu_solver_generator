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
#include "commonOperations.h"

int VERBOSE = 0;
int GENERATOR = 0;

Conf conf;

mode_t mode = MODE_FIRST; // print first solution by default

/**
 * @brief Command-line options parsing function.
 *
 * This function parses command-line options using getopt_long. It sets the corresponding
 * fields in the global configuration structure (conf) and adjusts global variables accordingly.
 *
 * @param argc Number of command-line arguments.
 * @param argv Array of command-line argument strings.
 */
void parse_options(int argc, char *argv[])
{
  // Define long options
  static struct option long_options[] = {
      {"help", no_argument, 0, 'h'},
      {"verbose", no_argument, 0, 'v'},
      {"output", required_argument, 0, 'o'},
      {"generate", optional_argument, 0, 'g'},
      {"all", no_argument, 0, 'a'},
      {"unique", no_argument, 0, 'u'},
      {0, 0, 0, 0}};

  // Parse command-line options
  int option_index = 0;
  int option;

  while ((option = getopt_long(argc, argv, "hvo:aug::", long_options, &option_index)) != -1)
  {
    switch (option)
    {
    case 'h':
      conf.help = true;
      break;
    case 'v':
      conf.verbose = true;
      VERBOSE = 1;
      break;
    case 'o':
      conf.output_file_name = optarg; // Store the output file name
      break;
    case 'a':
      conf.all = true;
      mode = MODE_ALL;
      if (conf.generator_mode)
      {
        errx(EXIT_FAILURE, "Error: -a is inconsistent with generator mode.");
      }
      break;
    case 'u':
      conf.unique = true;
      if (conf.solver_mode)
      {
        warnx("Warning: option 'unique' conflicts with solver mode, disabling it!");
        conf.unique = false;
      }
      break;
    case 'g':
      if (optarg != NULL)
      {
        int size = atoi(optarg);
        if (size == 4 || size == 8 || size == 16 || size == 32 || size == 64)
        {
          conf.size = size;
        }
        else
        {
          errx(EXIT_FAILURE, "Invalid grid size. Available sizes are 4, 8, 16, 32, 64.");
        }
      }
      else
      {
        conf.size = 8; // Use the default size
      }
      conf.generator_mode = true;
      GENERATOR = 1;
      break;
    default:
      printf("Unknown option");
      exit(EXIT_FAILURE);
    }
  }

  // Key information for the user
  if (conf.help)
  {
    print_file("./src/usage.txt");
    exit(EXIT_SUCCESS);
  }
  if (conf.verbose)
  {
    printf("Verbose mode is enabled!\n");
  }
  if (conf.all)
  {
    printf("Searching for all possible solutions.\n");
  }
  if (conf.unique)
  {
    printf("Generating a grid with a unique solution.\n");
  }
  if (argc == 1)
  {
    errx(EXIT_FAILURE, "error: no input grid given!");
  }
}

/**
 * @brief Main function to execute the Takuzu puzzle solver and generator.
 *
 * This function orchestrates the entire application, including grid generation, parsing, solving,
 * and output handling. It utilizes various helper functions and interacts with the global configuration
 * structure (conf) to determine the mode of operation and other options.
 *
 * @param argc Number of command-line arguments.
 * @param argv Array of command-line argument strings.
 * @return Integer indicating the exit status.
 */
int main(int argc, char *argv[])
{
  COLOR_GRID_SOLVED;
  // Print welcome message
  print_file("./src/welcome.txt");
  COLOR_RESET;

  COLOR_MODE;
  // Set the mode based on command-line arguments
  set_mode(argc, argv);
  COLOR_RESET;

  // Parse command-line options
  parse_options(argc, argv);

  // Initialize a Takuzu grid
  t_grid grid = {};

  // ---- GENERATING A GRID ---- //

  if (conf.generator_mode)
  {

    printf("Generating a grid of size: %dx%d:\n\n", conf.size, conf.size);
    generate_grid(&grid, conf.size, PERCENTAGE_TO_FILL);
    print_grid_info(&grid);

    if (conf.output_file_name)
    {
      conf.output_file = fopen(conf.output_file_name, "w");
      if (conf.output_file == NULL)
      {
        perror("error: cannot open output file for writing");
        exit(EXIT_FAILURE);
      }
      grid_print(&grid, conf.output_file);
      printf("Grid available in the file provided.\n");
      fclose(conf.output_file);
    }

    // ------------ DEBUG PURPOSES ------------ //
    // ------------ Uncomment if you wish to verify the solvability of all generated grids ---- //
    /*

    if (mode == MODE_FIRST || mode == MODE_ALL)
    {
       FOR DEBUG
      COLOR_MODE;
      printf("MODE %s enabled.\n\n", (mode == MODE_FIRST) ? "FIRST" : "ALL");
      COLOR_RESET;
      //t_grid *solved_grid = grid_solver(&grid, mode);

      if (solved_grid != NULL)
      {
        // Output the solved grid
        if (conf.output_file_name)
        {
          conf.output_file = fopen(conf.output_file_name, "w");
          if (conf.output_file == NULL)
          {
            perror("error: cannot open output file for writing");
            exit(EXIT_FAILURE);
          }
          grid_print(solved_grid, conf.output_file);
          printf("Output available in the file provided.\n");
          fclose(conf.output_file);
        }
        else
        {
          grid_print(solved_grid, stdout);
        }

        COLOR_GRID_SOLVED;
        printf("\nGrid is solved! :)\n\n");
        COLOR_RESET;
        grid_free(solved_grid);
      }
    }

    */
  }

  // Open output file if specified, otherwise use stdout
  if (!conf.generator_mode && conf.output_file_name)
  {
    conf.output_file = fopen(conf.output_file_name, "w");
    if (conf.output_file == NULL)
    {
      perror("error: cannot open output file for writing");
      exit(EXIT_FAILURE);
    }
  }
  else
  {
    conf.output_file = stdout;
  }

  if (conf.generator_mode)
  {
    fclose(conf.output_file);
  }

  // ---- PARSING A FILE ---- //

  if (!conf.generator_mode)
  {
    // Set the input file from command-line arguments
    conf.input_file = argv[argc - 1];
    grid_allocate(&grid, conf.size);

    // Parse the input file
    file_parser(&grid, conf.input_file);
    print_grid_info(&grid);

    if (mode == MODE_FIRST || mode == MODE_ALL)
    {
      COLOR_MODE;
      printf("MODE %s enabled\n\n", (mode == MODE_FIRST) ? "FIRST" : "ALL");

      COLOR_RESET;
      t_grid *solved_grid = grid_solver(&grid, mode);

      if (solved_grid != NULL)
      {
        // Output the solved grid
        if (conf.output_file_name)
        {
          conf.output_file = fopen(conf.output_file_name, "w");
          if (conf.output_file == NULL)
          {
            perror("error: cannot open output file for writing");
            exit(EXIT_FAILURE);
          }
          grid_print(solved_grid, conf.output_file);
          printf("\nOutput available in the file provided.\n");
          fclose(conf.output_file);
        }
        COLOR_GRID_SOLVED;
        printf("\nGrid is solved!\n\n");
        COLOR_RESET;
        grid_free(solved_grid);
      }
    }
  }

  // Free allocated memory for the grid
  grid_free(&grid);

  return 0;
}
