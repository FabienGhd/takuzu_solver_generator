#ifndef GRID_H
#define GRID_H
#include "takuzu.h"

void grid_print(t_grid *g, FILE *fd);
void grid_allocate(t_grid *grid, int size);
void grid_free(t_grid *grid);
void grid_copy(t_grid *gs, t_grid *gd);
void set_cell(int i, int j, t_grid *grid, char value);
char get_cell(int i, int j, t_grid *grid);
bool is_valid(t_grid *grid);
bool is_consistent(t_grid *g);
bool is_equal_zeros_and_ones(t_grid *grid);

#endif /* GRID_H */
