#ifndef GENERATION_H
#define GENERATION_H
#include "takuzu.h"

void generate_grid(t_grid *grid, int size, int percentage);
t_grid *create_empty_grid(int size);
int calculate_percentage(int number, double percentage);
bool has_solution(t_grid *grid);

#endif /* GENERATION_H */