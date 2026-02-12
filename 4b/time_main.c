#include <stdio.h> 
#include <stdlib.h> 
#include <string.h> 
#include <time.h> 
#include <sys/time.h> 
#include "base.h" 
#include "tree_private.h" 
#include "tree.h" 
#include "read.h" 
#include "func.h"

int main() {
	srand(time(NULL));
	int mark1 = 0, count = 0, len = 1, arr_size = 100, type = 0, exp_count = 10, mark2;
	unsigned int arr_key[arr_size], key = 0;
	Info *info_struct;
	char *arr_info[arr_size], *info;
	double ans = 0;
	Tree *t = NULL;
	while (type >= 0) {
		printf("Input type (1 - insert, 2 - del, 3 - search, 4 - serach_max_delta): ");
		mark1 = input(&type, 0);
		if (mark1 == ERR_EOF || type > 4 || type < 1) return 0;
		printf("Input count: ");
		mark1 = input(&count, 0);
		if (mark1 == ERR_EOF) return 0;
		for (int k = 0; k < exp_count; k++) {
			ans = 0;
			mark1 = tree_create(&t);
			if (mark1 == ERR_MEM) return 0;
			mark1 = tree_generate(t, count);
			if (mark1 == ERR_MEM) return 0;
			for (int j = 0; j < 10; j++) {
				for (int i = 0; i < arr_size; i++) {
					if (type == 1) {
						info = random_info(len);
						arr_info[i] = info;
					}
					key = (unsigned int)rand();
					arr_key[i] = key;
				}
				struct timeval tv1, tv2;
				gettimeofday(&tv1, NULL);
				for (int i = 0; i < arr_size; i++) {
					if (type == 1) mark2 = tree_insert(t, arr_key[i], arr_info[i]);
					else if (type == 2) mark2 = tree_del(t, arr_key[i]);
					else if (type == 3) mark2 = tree_search(t, arr_key[i], 1, &info_struct);
					else if (type == 4) mark2 = tree_search_delta(t, arr_key[i], 1, &info_struct);
				}
				gettimeofday(&tv2, NULL);
				ans += ((double)(tv2.tv_usec - tv1.tv_usec) + 1000000 * (double) (tv2.tv_sec - tv1.tv_sec)) / arr_size;
				tree_free(t);
				t = NULL;
				mark1 = tree_create(&t);
				if (mark1 == ERR_MEM) return 0;
				mark1 = tree_generate(t, count);
				if (mark1 == ERR_MEM) {
					tree_free(t); 
					return 0; 
				} 
				for (int i = 0; i < arr_size && type == 1; i++) free(arr_info[i]); 
			} 
			tree_free(t); 
			count *= 2; 
			printf("%lf\n", ans / exp_count); 
		} 
	} 
	return 0; 
}
