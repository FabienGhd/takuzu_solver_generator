#ifndef HELPERHEURISTICS_H
#define HELPERHEURISTICS_H
#include "takuzu.h"

bool fill_column(int column, char character, t_grid *grid);
bool fill_row(int row, char character, t_grid *grid);
char get_opposite_char(int i, int j, t_grid *g);

#endif /* HELPERHEURISTICS_H */