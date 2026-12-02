CC = gcc
CFLAGS = -Wall -Wextra -Werror
PREFIX = /usr/local

converto: converto.c
	$(CC) $(CFLAGS) converto.c -o converto

install: converto
	install -Dm755 converto $(DESTDIR)$(PREFIX)/bin/converto

uninstall:
	rm -f $(DESTDIR)$(PREFIX)/bin/converto

clean:
	rm -f converto