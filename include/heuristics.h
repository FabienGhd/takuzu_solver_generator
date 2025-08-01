#ifndef HEURISTICS_H
#define HEURISTICS_H
#include "takuzu.h"

bool fill_opposite_neighbors(t_grid *grid);
bool fill_half_filled_lines(t_grid *grid);
bool fill_in_between(t_grid *g);
int apply_heuristics(t_grid *grid);

#endif /* HEURISTICS_H */