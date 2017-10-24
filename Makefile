# flash - keyboard backligh controller
# See LICENSE file for copyright and license details

include config.mk

SRC = flash.c
OBJ = ${SRC:.c=.o}

all: options flash

options:
	@echo flash build options:
	@echo "CFLAGS  = ${CFLAGS}"
	@echo "LDFLAGS = ${LDFLAGS}"
	@echo "CC      = ${CC}"

.c.o:
	@echo CC $<
	@${CC} -c ${CFLAGS} $<

flash.o: flash.h

${OBJ}: config.mk

flash: ${OBJ}
	@echo CC -o $@
	@${CC} -o $@ ${OBJ} ${LDFLAGS}

clean:
	@echo cleaning...
	rm -f flash ${OBJ}

dist: clean
	@echo creating dist tarball
	@mkdir -p flash-${VERSION}
	@cp -R LICENSE Makefile README.md config.mk flash.h ${SRC} flash-${VERSION}
	@tar -cf flash-${VERSION}.tar flash-${VERSION}
	@gzip flash-${VERSION}.tar
	@rm -rf flash-${VERSION}


install: all
	@echo installing executable file to ${DESTDIR}${PREFIX}/bin
	@mkdir -p ${DESTDIR}${PREFIX}/bin
	@cp -f flash ${DESTDIR}${PREFIX}/bin
	@chmod 755 ${DESTDIR}${PREFIX}/bin/flash

uninstall:
	@echo removing executable file from ${DESTDIR}${PREFIX}/bin
	@rm -f ${DESTDIR}${PREFIX}/bin/flash

.PHONY: all options clean dist install uninstall

	
