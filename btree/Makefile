LIB=../db3.a
OBJS = bt_creat.o bt_delet.o bt_eqkey.o bt_gtkey.o bt_insrt.o bt_keycm.o \
    bt_ltkey.o bt_remov.o bt_trav.o bt_undfl.o btree.o
CFLAGS = -I..

lib	:	$(OBJS)
	ar -rs $(LIB) $(OBJS)

install	:	lib

clean	:
	rm -f $(OBJS)
	
clobber	:	clean
