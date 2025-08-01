#ifndef BACKTRACKING_H
#define BACKTRACKING_H
#include "takuzu.h"

typedef struct
{
    int row;
    int column;
    char choice; // This can be '0' or '1'
} choice_t;

typedef enum
{
    MODE_FIRST,
    MODE_ALL
} mode_t;

void grid_choice_print(const choice_t c);
void grid_choice_apply(t_grid *g, const choice_t choice);
bool grid_choice(t_grid *grid, choice_t *choice);
void grid_solver_rec(t_grid *g, const mode_t mode, t_grid *sol, int *i, bool log);
t_grid *grid_solver(t_grid *g, const mode_t mode);
choice_t get_random_empty_cell(t_grid *grid);

#endif /* BACKTRACKING_H */
