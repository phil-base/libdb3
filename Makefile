
MODULE=db3
LIB=$(MODULE).a
HEADERS=$(MODULE).h

RM	= rm -f

#
# For installing...
#
PREFIX	= /usr/local
INSTALL	= install -cS


lib	:
	cd free; make
	cd btree; make
	cd mkf; make
	cd text; make

install	:	$(LIB)
	cd free; make install
	cd btree; make install
	cd mkf; make install
	cd text; make install
	-mkdir -p $(PREFIX)/include/$(MODULE)
	$(INSTALL) -m 444 $(LIB) $(PREFIX)/lib/lib$(LIB)
	$(INSTALL) -m 444 $(HEADERS) $(PREFIX)/include/$(MODULE)

test	:
	cd testing; make all

all	: lib test

clean	:	
	cd free; make clean
	cd btree; make clean
	cd mkf; make clean
	cd text; make clean
	cd testing; make clean

clobber	:	clean
	cd free; make clobber
	cd btree; make clobber
	cd mkf; make clobber
	cd text; make clobber
	cd testing; make clobber
	$(RM) $(LIB)


