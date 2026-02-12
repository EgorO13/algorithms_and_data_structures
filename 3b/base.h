#ifndef BASE_H
#define BASE_H

typedef enum err {
	ERR_OK,
	ERR_BAD,
	ERR_MEM,
	ERR_EOF,
	ERR_OVF,
	ERR_FILE,
} err;

typedef enum Busy {
	DELETED = -1,
	VIRGIN = 0,
	RECORDED = 1,
} Busy;

#endif
