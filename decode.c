#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stdarg.h>
#include <sys/types.h>
#include "base64.h"

char		*progname;
int		col;

/************************************************************************
 ********************             ERROUT             ********************
 ************************************************************************/
void
errout(char *fmt, ...)
{
    va_list	ap;
    char	temp[256];

    sprintf(temp, "%s: ", progname);
    va_start(ap, fmt);
    vsprintf(temp+strlen(temp), fmt, ap);
    va_end(ap);
    if (errno)
	perror(temp);
    else
	fprintf(stderr, "%s\n", temp);
    exit(3);
}

/*********************               X               ********************/
static int
read4(FILE *fp, u_char *dst)
{
    int		ch, len;

    len = 0;
    memset(dst, 0, 4);
    while ((ch = fgetc(fp)) != EOF)
    {
	if (isspace(ch))
	    continue;
	dst[len] = ch;
	if (++len >= 4)
	    return(len);
    }
    return(len);
}

/************************************************************************
 ********************              MAIN              ********************
 ************************************************************************/
int
main(int argc, char *argv[])
{
    int		i, ch, len, nbits;
    u_char	encoded[4], decoded[3];
    encode_t	*e;

    progname = argv[0];
    for (i = strlen(progname) - 1; i >= 0 && progname[i] != '/'; --i);
    progname += (i + 1);

    while (!(feof(stdin) | ferror(stdin)))
    {
	if ((len = read4(stdin, encoded)) == 0)
	    break;
	if (len != 4)
	    errout("bad base64 encoding (short read)");
	memset(decoded, 0, 3);
	if ((nbits = decode_4_bytes(encoded, decoded)) < 0)
	    errout("bad base64 encoding (bad char)");
	len = (nbits + 2) / 8; // turn bit count into byte count
	fwrite(decoded, len, 1, stdout);
    }

    exit(0);
}
