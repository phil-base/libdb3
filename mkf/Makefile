LIB=../db3.a
OBJS = kcheck.o kclose.o kdelete.o kf_acces.o kf_datal.o kf_datau.o \
    kf_indxl.o kf_keysz.o kf_trav.o kinsert.o knext.o knextkey.o \
    kopen.o kprev.o kread.o kseekkey.o ktrydele.o ktrynext.o ktryprev.o \
    ktryread.o kunlock.o kwrite.o mkf.o
CFLAGS = -I..

lib	:	$(OBJS)
	ar -rs $(LIB) $(OBJS)

install	:	lib

clean	:
	rm -f $(OBJS)
	
clobber	:	clean
