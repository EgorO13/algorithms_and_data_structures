#ifndef TABLE_H
#define TABLE_H
#include "base.h"
#include "private_table.h"

typedef struct Cell Cell; 
typedef struct Table Table;
//err table_input(Table **t_);
err table_create(Table **t, int step, int cap); 
err table_search(Table *t, unsigned int key, unsigned int *info);
err table_insert(Table *t, unsigned int key, unsigned int info);
err table_del(Table *t, unsigned int key);
err table_print(Table *t);
err table_free(Table *t);

#endif
