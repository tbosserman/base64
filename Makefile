CFLAGS=-g

all: encode decode

encode.o: encode.c base64.h

decode.o: decode.c base64.h

encode: encode.o base64.o
	$(CC) -o $@ $^

decode: decode.o base64.o
	$(CC) -o $@ $^

clean:
	$(RM) *.o encode decode
