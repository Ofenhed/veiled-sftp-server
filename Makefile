CFLAGS+=-std=c2x -O2 -fPIC
LDFLAGS+=-O2 -fPIE -pie

-include personal.mk

SRCS=backup-sftp.c
TARGET=backup-sftp

all: ${TARGET}

${TARGET}: ${SRCS:.c=.o}
	${CC} ${LDFLAGS} ${.ALLSRC} -o ${.TARGET}

.c.o:
	${CC} ${CFLAGS} -c ${.IMPSRC} -o ${.TARGET}

clean:
	rm -f ${SRCS:.c=.o} ${TARGET}

install: ${TARGET}
	install -m 755 -o root -g wheel ${TARGET} /usr/libexec/backup-sftp-server

.PHONY: all clean install
