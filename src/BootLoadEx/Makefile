TARGET_LIB=libbootloadex.a

C_OBJS = \
	crt0.o \
	bootloadex.o \
	scanner.o \
	pspbtcnf.o \
	vitaflash.o \
	seedkey639.o \
	seedkey620.o \
	seedkey570.o \
	seedkey550.o \
	seedkey500.o \
	seedkey421.o \
	seedkey420.o \
	seedkey401.o \
	seedkey340.o \
	seedkey310.o \
	seedkey271.o \
	seedkey660tt.o \
	seedkey502tt.o \
	seedkey555tt.o \
	patches_psp.o \
	patches_vita.o \
	bootloadex_ark.o \
	bootloadex_pro.o \
	bootloadex_lme.o \
	bootloadex_m33.o \


OBJS = $(C_OBJS)

all: $(TARGET_LIB)

PSPSDK=$(shell psp-config --pspsdk-path)

CC=psp-gcc
INCDIR = ../../include
CFLAGS = -std=c99 -Wall -Os -G0 -fno-pic
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti
ASFLAGS = $(CFLAGS)
LIBDIR =

PSPSDK=$(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak
