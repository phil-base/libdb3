/**
 *
 * Copyright (c) 2006 Base Information Systems (http://www.base.com.au)
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy of
 * this software and associated documentation files (the "Software"), to deal in
 * the Software without restriction, including without limitation the rights to
 * use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies
 * of the Software, and to permit persons to whom the Software is furnished to do
 * so, subject to the following conditions:

 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 *
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "db3.h"

#define	UNIT	1
#define	UNIT_2	2
#define	MXTEXT	11

static const char *text[] =
{
    "K_OK",         /* 0 */
    "K_NRS",        /* 1 */
    "K_NSR",        /* 2 */
    "K_RIU",        /* 3 */
    "K_NSF",        /* 4 */
    "K_UIU",        /* 5 */
    "K_RE",         /* 6 */
    "IS_LOCKED",    /* 7 */
    "NOT_LOCKED",   /* 8 */
    "K_INV",        /* 9 */
    "K_VER",        /* 10 */
};

typedef struct key_t	key_t;
typedef struct data_t	data_t;
typedef struct rec_t	rec_t;

struct key_t
{
    char	a[5];   /* DB key length = 4 */
    char	b[11];  /* DB key length = 10 */
    char	c[2];   /* DB key length = 1 */
    char	d[5];   /* DB key length = 4 */
};

struct data_t
{
    char	d[16];  /* 16 bytes: rlen=8 stored in DB, larger local buffer */
};

struct rec_t
{
    key_t	key;
    data_t	data;
};

static int display(const char *should, const char *func, int was)
{
	if (was >= MXTEXT)
	{
		fprintf(stderr, "display: non standard return code\n");
		exit(1);
	}

	printf("%s:\tshould return %s\treturned %s\n", func, should, text[was]);
	return 0;
}

int main(void)
{
	int		status;

	int32_t keys;
	int32_t keylen[KF_MXKY];
	int32_t rlen;

	rec_t	rec;
	char	key[10];
	char	buff[10];

	unlink("kftest.dat");

	keys = 4;
	keylen[0] = 4;
	keylen[1] = 10;
	keylen[2] = 1;
	keylen[3] = 4;
	rlen = 8;
	status = kopen(UNIT, "kftest.dat", KF_CREAT, &keys, keylen, &rlen);
	display("K_OK", "kopen", status);

	printf("TEST INSERT\n");
	/* test first insert */
	strcpy(rec.key.a, "1234");
	strcpy(rec.key.b, "abcdefghij");
	strcpy(rec.key.c, "1");
	strcpy(rec.key.d, "4321");
	strcpy(rec.data.d, "record 1");
	status = kinsert(UNIT, (char *)&rec.key, (char *)&rec.data);
	display("K_OK", "kinsert", status);

	/* test duplicate key */
	status = kinsert(UNIT, &rec.key, &rec.data);
	display("K_RE", "kinsert", status);

	strcpy(rec.key.a, "2345");
	strcpy(rec.key.b, "cdefghijkl");
	strcpy(rec.key.c, "4");
	strcpy(rec.key.d, "3210");
	strcpy(rec.data.d, "record 2");
	status = kinsert(UNIT, &rec.key, &rec.data);
	display("K_OK", "kinsert", status);

	strcpy(rec.key.a, "3456");
	strcpy(rec.key.b, "bcdefghijk");
	strcpy(rec.key.c, "2");
	strcpy(rec.key.d, "2109");
	strcpy(rec.data.d, "record 3");
	status = kinsert(UNIT, &rec.key, &rec.data);
	display("K_OK", "kinsert", status);

	strcpy(rec.key.a, "4567");
	strcpy(rec.key.b, "efghijklmn");
	strcpy(rec.key.c, "3");
	strcpy(rec.key.d, "0987");
	strcpy(rec.data.d, "record 4");
	status = kinsert(UNIT, &rec.key, &rec.data);
	display("K_OK", "kinsert", status);

	strcpy(rec.key.a, "5678");
	strcpy(rec.key.b, "defghijklm");
	strcpy(rec.key.c, "5");
	strcpy(rec.key.d, "1098");
	strcpy(rec.data.d, "record 5");
	status = kinsert(UNIT, &rec.key, &rec.data);
	display("K_OK", "kinsert", status);

	/* test knext */
	printf("TEST KNEXT\n");
	strcpy(rec.key.a, "0000");
	knext(UNIT, 0, &rec.key, &rec.data);
	printf("%.4s <%.8s> ", rec.key.a, rec.data.d);
	knext(UNIT, 0, &rec.key, &rec.data);
	printf("%.4s <%.8s> ", rec.key.a, rec.data.d);
	knext(UNIT, 0, &rec.key, &rec.data);
	printf("%.4s <%.8s> ", rec.key.a, rec.data.d);
	knext(UNIT, 0, &rec.key, &rec.data);
	printf("%.4s <%.8s> ", rec.key.a, rec.data.d);
	knext(UNIT, 0, &rec.key, &rec.data);
	printf("%.4s <%.8s>\n", rec.key.a, rec.data.d);

	strcpy(rec.key.a, "0000");
	while (knext(UNIT, 0, &rec.key, &rec.data) == K_OK)
		printf("%.4s <%.8s> ", rec.key.a, rec.data.d);
	printf("\n");

	strcpy(rec.key.b, "0000000000");
	while (knext(UNIT, 1, &rec.key, &rec.data) == K_OK)
		printf("%.10s <%.8s>\n", rec.key.b, rec.data.d);
	printf("\n");

	strcpy(rec.key.c, "0");
	while (knext(UNIT, 2, &rec.key, &rec.data) == K_OK)
		printf("%.1s <%.8s> ", rec.key.c, rec.data.d);
	printf("\n");

	strcpy(rec.key.d, "0000");
	while (knext(UNIT, 3, &rec.key, &rec.data) == K_OK)
		printf("%.4s <%.8s> ", rec.key.d, rec.data.d);
	printf("\n");

	/* test kprev */
	printf("TEST KPREV\n");
	strcpy(rec.key.a, "9999");
	kprev(UNIT, 0, &rec.key, &rec.data);
	printf("%.8s ", rec.data.d);
	kprev(UNIT, 0, &rec.key, &rec.data);
	printf("%.8s ", rec.data.d);
	kprev(UNIT, 0, &rec.key, &rec.data);
	printf("%.8s ", rec.data.d);
	kprev(UNIT, 0, &rec.key, &rec.data);
	printf("%.8s ", rec.data.d);
	kprev(UNIT, 0, &rec.key, &rec.data);
	printf("%.8s\n", rec.data.d);

	strcpy(rec.key.a, "9999");
	while (kprev(UNIT, 0, &rec.key, &rec.data) == K_OK)
		printf("%.8s ", rec.data.d);
	printf("\n");

		/* end */
	printf("TEST KREAD\n");
	strcpy(key, "4444");
	status = kread(UNIT, 0, key, buff);
	display("K_NSR", "kread", status);
	strcpy(key, "4567");
	memset(buff, 0, 10);
	status = kread(UNIT, 0, key, buff);
	display("K_OK", "kread", status);
	printf("Should be <record 4> ==> %-9.9s\n", buff);

	/* test kwrite */
	printf("TEST KWRITE\n");
	strcpy(key, "3456");
	kread(UNIT, 0, key, buff);
	printf("Should be <record 3> ==> %.8s\n", buff);
	strcpy(buff, "43210987");
	status = kwrite(UNIT, buff);
	display("K_OK", "kwrite", status);
	strcpy(key, "3456");
	strcpy(buff, "--------");
	kread(UNIT, 0, key, buff);
	printf("Should be <43210987> ==> %s\n", buff);

	/* test kdelete */
	printf("TEST KDELETE\n");
	strcpy(key, "0000");
	knext(UNIT, 0, key, buff);
	printf("%.8s ", buff);
	knext(UNIT, 0, key, buff);
	printf("%.8s ", buff);
	knext(UNIT, 0, key, buff);
	printf("%.8s ", buff);
	knext(UNIT, 0, key, buff);
	printf("%.8s ", buff);
	knext(UNIT, 0, key, buff);
	printf("%.8s\n", buff);

	strcpy(key, "4567");
	kread(UNIT, 0, key, buff);
	printf("Deleting %s\n", buff);
	status = kdelete(UNIT, 0, key);
	display("K_OK", "kdelete", status);
	strcpy(key, "0000");
	knext(UNIT, 0, key, buff);
	printf("%.8s ", buff);
	knext(UNIT, 0, key, buff);
	printf("%.8s ", buff);
	knext(UNIT, 0, key, buff);
	printf("%.8s ", buff);
	knext(UNIT, 0, key, buff);
	printf("%.8s\n", buff);

	kclose(UNIT);
	return 0;
}
