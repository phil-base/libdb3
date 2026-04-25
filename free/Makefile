LIB=../db3.a
OBJS = fr_close.o fr_fill.o fr_find.o fr_free.o fr_open.o fr_read.o \
    fr_write.o fr_zero.o
CFLAGS = -I..

lib	:	$(OBJS)
	ar -rs $(LIB) $(OBJS)

install	:	lib

clean	:
	rm -f $(OBJS)
	
clobber	:	clean
