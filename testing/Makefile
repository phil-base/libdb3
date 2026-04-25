LIB=../db3.a
TARGETS=bttest bttest1

all	:	$(TARGETS)

bttest	:	bttest.c
	gcc -o bttest -I.. bttest.c $(LIB)

bttest1	:	bttest1.c
	gcc -o bttest1 -I.. bttest1.c $(LIB)

clean	:

clobber	:	clean
	rm -f $(TARGETS) kftest.dat bttest.dat
