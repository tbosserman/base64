#include <sys/types.h>

typedef struct {
    int		leftover;
    int		rshift;
} encode_t;

extern encode_t *init_encode();
extern int	end_encode(encode_t *);
extern int	encode_byte(encode_t *, int);
extern int	decode_4_bytes(u_char *, u_char *);
