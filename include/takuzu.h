#ifndef TAKUZU_H
#define TAKUZU_H

#define MAX_GRID_SIZE 64 // Maximum grid size
#define PERCENTAGE_TO_FILL 50

// Utilizing colors to enhance the user interface.
#define COLOR_MODE printf("\e[0;93m"), fprintf(stderr, "\e[0;93m")
#define COLOR_GRID_SOLVED printf("\e[0;92m"), fprintf(stderr, "\e[0;92m")
#define COLOR_RESET printf("\e[0m"), fprintf(stderr, "\e[0m")

extern int VERBOSE;
extern int GENERATOR;

typedef struct t_grid
{
  int size;   // Number of elements in a row
  char *grid; // Pointer to the grid
} t_grid;

typedef struct Conf
{
  bool generator_mode;
  bool solver_mode;
  FILE *output_file;
  char *output_file_name;
  char *input_file;
  bool help;
  bool verbose;
  bool all;
  bool unique;
  int size;
} Conf;

extern Conf conf;

int main(int argc, char *argv[]);
void parse_options(int argc, char *argv[]);

#endif /* TAKUZU_H */
