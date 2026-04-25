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

#include	<stdio.h>
#include	<fcntl.h>
#include	<stdlib.h>
#include	<time.h>
#include	<string.h>
#include	"db3.h"

#define	UNIT	1
#define	MXTEXT	9

char	*text[] =
{
    "K_OK",
    "K_NRS",
    "K_NSR",
    "K_RIU",
    "K_NSF",
    "K_UIU",
    "K_RE",
    "IS_LOCKED",
    "NOT_LOCKED",
};

typedef struct rec_t	rec_t;

struct rec_t
{
	char key[10];
};

main(argc, argv)
int		argc;
char	*argv[];
{
	long	keys;
	long	keylen;
	long	rlen;
	int	i,
		j;
	int	num_records;
	long	start,
		insert,
		list,
		delete;

	 rec_t	rec;
	 char	buff[15];

	/*_fmode = O_BINARY;*/

	if(argc >= 2)
		num_records = atoi(argv[1]);

	else
		num_records = 256;

	start = time(NULL);
	srand((unsigned)time(NULL));

	keys = 1;
	keylen = 10;
	rlen = 15;

	unlink("bttest.dat");

	kopen(UNIT, "bttest.dat", KF_CREAT, &keys, &keylen, &rlen);

	strcpy(buff, "record ");

	printf("TEST INSERT\nInserting %d records\n", num_records);
	for(i = 0; i < num_records; i++)
	{
		sprintf(&buff[7], "%d", i + 1);
		printf(buff);

		for(j = 0; j < 9; j++)
			rec.key[j] = (char)('A' + (rand() % 53));
		rec.key[9] = '\0';

		if(kinsert(UNIT, rec.key, buff) != K_OK)
		{
			printf("kinsert() ! OK");
			--i;
		}

		else
			putchar('\r');
	}

	printf("\n\nTime taken for insertion: %ld seconds\n\n", (insert = time(NULL)) - start);

	if(argc != 3)
	{
		printf("Listing:\n");
		i = 0;
		strcpy(rec.key, "         ");
		while(knext(UNIT, 0, rec.key, buff) == K_OK)
			printf("%d:\t%.10s <%s>\r", ++i, rec.key, buff);

		printf("\n\nListing took %ld seconds\n\n",
				(list = time(NULL)) - insert);

		printf("Deleting every second record:\n");

		i = 0;
		strcpy(rec.key, "         ");
		while(knext(UNIT, 0, rec.key, buff) == K_OK)
		{
			printf("\rDeleting: %d:\t%.10s <%s> ", ++i, rec.key, buff);
			if((j = kdelete(UNIT, 0, rec.key)) != K_OK)
				printf("kdelete: %d", j);
			knext(UNIT, 0, rec.key, buff);
		}

		printf("\n\nDeleting took %ld seconds\n\n",
				(delete = time(NULL)) - list);

		printf("\n\nListing:\n");
		i = 0;
		strcpy(rec.key, "         ");
		while(knext(UNIT, 0, rec.key, buff) == K_OK)
			printf("%d:\t%.10s <%s>\r", ++i, rec.key, buff);

		printf("\n\nSecond listing took %ld seconds\n\n",
				time(NULL) - delete);

		printf("\n\nEverything took %ld seconds\n", time(NULL) - start);
	}
	return 0;
}
