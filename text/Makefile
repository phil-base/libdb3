LIB=../db3.a
OBJS = tx_free.o tx_read.o tx_write.o
CFLAGS = -I..

lib	:	$(OBJS)
	ar -rs $(LIB) $(OBJS)

install	:	lib

clean	:
	rm -f $(OBJS)
	
clobber	:	clean
