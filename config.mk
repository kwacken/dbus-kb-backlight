# version
VERSION = 0.1

# Customize below to fit your system

# paths
PREFIX = /usr/local

# includes and libs
INCS = -I. -I/usr/include \
       `pkg-config --cflags dbus-1`
LIBS = -L/usr/lib -lm \
       `pkg-config --libs dbus-1`

# flags
CPPFLAGS = -DVERSION=\"${VERSION}\"
CFLAGS += -g -std=c11 -Wall -pedantic ${INCS} ${CPPFLAGS}
LDFLAGS += -g ${LIBS}

# compiler and linker
# CC = cc
