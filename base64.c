#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include "base64.h"

static u_char	*dict =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

#define get_byte(s) (*s == '\0' ? 0 : *s++)

/*********************          ENCODE_BYTE          ********************/
int
encode_byte(encode_t *e, int ch)
{
    int		byte, lshift;

    byte = 0;
    if (e->rshift > 6)
    {
	byte = dict[e->leftover] << 8;
	e->rshift = 2;
	e->leftover = 0;
    }
    byte |= dict[e->leftover | (ch >> e->rshift)];
    lshift = 6 - e->rshift;
    e->leftover = (ch << lshift) & 0x3F;
    e->rshift += 2;
    return(byte);
}

/*********************          INIT_ENCODE          ********************/
encode_t *
init_encode()
{
    encode_t	*e;

    e = malloc(sizeof(e));
    e->leftover = 0;
    e->rshift = 2;
    return(e);
}

/*********************          END_ENCODE           ********************/
int
end_encode(encode_t *e)
{
    int		byte;

    byte = encode_byte(e, 0);
    free(e);
    return(byte);
}

/*********************            LOOKUP             ********************/
static int
lookup(int ch)
{
    int		i;

    for (i = 0; dict[i] && dict[i] != ch; ++i);
    return (dict[i] == '\0' ? -1 : i);
}


/*********************        DECODE_4_BYTES         ********************/
int
decode_4_bytes(u_char *src, u_char *dst)
{
    int		i, len, ch, ch2;
    u_char	decoded[4];

    len = 0;
    memset(decoded, 0, 4);
    for (i = 0; i < 4; ++i)
    {
	if ((ch = src[i]) == '=')
	    continue;
	if ((ch2 = lookup(ch)) < 0)
	{
	    fprintf(stderr, "lookup failed: %c (0x%X)\n", ch, ch);
	    return(-1);
	}
	decoded[i] = ch2;
	len += 6;
    }

    dst[0] = (decoded[0] << 2) | (decoded[1] >> 4);
    dst[1] = (decoded[1] << 4) | (decoded[2] >> 2);
    dst[2] = (decoded[2] << 6) | decoded[3];

    return(len);
}
