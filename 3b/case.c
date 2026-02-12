#include <stdio.h>
#include <stdlib.h>
#include "table.h"
#include "base.h"
#include "read.h"
#include "private_table.h"

err case_search(Table *t) {
	unsigned info = 0;
	int mark1, mark2, s;
	printf("Input unsigned search key: ");
	mark1 = input(&s, 0);
	if (mark1 == -1) return ERR_EOF; 
	mark2 = table_search(t, (unsigned)s, &info);
	if (mark2 == ERR_OK) {
		printf("Info: %d\n", info);
		return ERR_OK;
	}
	else {
		printf("Not found\n");
		return ERR_BAD;
	}
}

err case_del(Table *t) {
	int d = 0;
	int mark1, mark2;
	printf("Input unsigned del key: ");
	mark1 = input(&d, 0);
	if (mark1 == -1) return ERR_EOF;
	mark2 = table_del(t, (unsigned)d);
	if (mark2 == ERR_OK) {
		return ERR_OK;
	}
	else {
		printf("Not del\n");
		return ERR_BAD;
	}
}

err case_insert(Table *t) {
	int mark1, mark2, mark3, i, info;
	printf("Input unsigned add key: ");
	mark1 = input(&i, 0);
	if (mark1 == -1) return ERR_EOF;
	printf("Input unsigned info: ");
	mark2 = input(&info, 0);
	if (mark2 == -1) return ERR_EOF;
	mark3 = table_insert(t, (unsigned)i, (unsigned)info);
	if (mark3 == ERR_OVF) printf("OVF\n");
	else if(mark3 == ERR_BAD) printf("Double key\n");
	else if(mark3 == ERR_MEM) printf("No table\n");
	return ERR_OK;
}
