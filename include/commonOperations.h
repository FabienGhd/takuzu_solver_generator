#ifndef COMMONOPERATIONS_H
#define COMMONOPERATIONS_H
#include "takuzu.h"

void print_grid_info(t_grid *grid);
void set_mode(int argc, char *argv[]);
bool check_char(const char c);
bool has_triple_in_row(int row, t_grid *g);
bool has_triple_in_column(int col, t_grid *g);
bool are_rows_equal(int row1, int row2, t_grid *g);
bool are_columns_equal(int col1, int col2, t_grid *g);
int find_first_empty_in_col(int col, t_grid *g);
int find_first_empty_in_row(int row, t_grid *g);
int rand_int(int max);
int count_occurrences(int index, bool isRow, char value, t_grid *grid);

#endif /* COMMONOPERATIONS_H */
