#ifndef BASE_H
#define BASE_H

typedef enum err {
	ERR_OK = 0,
	ERR_BAD = 1,
	ERR_FILE = 1,
	ERR_EOF = -1,
	ERR_MEM = 1,
} err;

#endif
