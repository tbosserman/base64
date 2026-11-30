#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stdarg.h>
#include <sys/types.h>
#include "base64.h"

char		*progname;
int		col;

void
write_char(int ch)
{
    if (col >= 76)
    {
	col = 0;
	putchar('\n');
    }
    putchar(ch & 0xFF);
    ++col;
}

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

/************************************************************************
 ********************              MAIN              ********************
 ************************************************************************/
int
main(int argc, char *argv[])
{
    int		i, ch, len;
    u_char	line[256];
    encode_t	*e;

    progname = argv[0];
    for (i = strlen(progname) - 1; i >= 0 && progname[i] != '/'; --i);
    progname += (i + 1);

    e = init_encode();
    col = 0;
    while ((len = fread(line, 1, sizeof(line), stdin)) > 0)
    {
	for (i = 0; i < len; ++i)
	{
	    if ((ch = encode_byte(e, line[i])) > 0xFF)
		write_char(ch >> 8);
	    write_char(ch);
	}
    }
    ch = end_encode(e);
    write_char(ch > 0xFF ? ch >> 8 : ch);
    if (col % 4)
	for (i = 4 - (col % 4); i > 0; --i)
	    putchar('=');
    putchar('\n');

    exit(0);
}
