#ifndef READ_H
#define READ_H
#include "table.h"
#include "base.h"
#include "private_table.h"

err bin_read(Table **table, char *namef);
err bin_write(Table *t, char *namef); 
err input(int *n, int flag);
err table_input(Table **t_);

#endif
