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

#include <stdio.h>
#include	<stdlib.h>
#include	<time.h>
#include	<string.h>
#include	<mem.h>
#include <conio.h>
#include <graphics.h>
#include	"db3.h"
#include	"ml.h"

int uncompress(unsigned char *source, unsigned char *dest, int s_size);

int	status;
char	*progname;
char	buffer[MXINPUT];
void	*img_buf;

rec_t	rec;

void trimnl(char *s)
{
	char	*p;

	for (p = s; *p; ++p)
		if (*p == '\n')
		{
			*p = '\0';
			return;
		}
}

void rpad(char *s, long len)
{
	trimnl(s);
	while (strlen(s) < len)
		strcat(s, " ");
}

void prec()
{
	/* print the record */
	cleardevice();
	uncompress(rec.data.image, img_buf, rec.data.size);
	putimage(1, 1, img_buf, COPY_PUT);

	gotoxy(1, 8);
	printf("   Name : %*.*s\n", MXKEY, MXKEY, rec.key.name1);
	printf("Cuisine : %*.*s\n", MXKEY, MXKEY, rec.key.cuisine1);
	printf("-----------------------------------------------------\n");
	printf("%s", rec.data.text);
	printf("-----------------------------------------------------\n");
	printf("Hit a key to continue ... ");
	getch();
}

void bycuisine()
{
	printf("Cuisine : ");
	fgets(buffer, MXINPUT, stdin);

	rpad(buffer, MXKEY);
	strncpy(rec.key.cuisine2, buffer, MXKEY);
	strncpy(rec.key.name2, "            ", MXKEY);

	setgraphmode(VGAHI);

	for(;;)
	{
		/* read record and check status */
		status = knext(UNIT, 1, (char *)&rec.key, (char *)&rec.data);
		if(status == K_NSR)
			break;
		if(status != K_OK)
		{
			fprintf(stderr, "%s: knext returned %s\n",
					progname, errtext[status]);
			exit(1);
		}

		/* check if it is the same cuisine */
		if(strncmp(rec.key.cuisine2, buffer, MXKEY) != 0)
			break;

		/* print the record */
		prec();
	}
}

void byname()
{
	printf("name : ");
	fgets(buffer, MXINPUT, stdin);

	rpad(buffer, MXKEY);
	strncpy(rec.key.name1, buffer, MXKEY);
	strncpy(rec.key.cuisine1, "            ", MXKEY);

	setgraphmode(VGAHI);

	for(;;)
	{
		/* read record and check status */
		status = knext(UNIT, 0, (char *)&rec.key, (char *)&rec.data);
		if (status == K_NSR)
			break;
		if (status != K_OK)
		{
			fprintf(stderr, "%s: knext returned %s\n",
					progname, errtext[status]);
			exit(1);
		}

		/* check if it is the same name */
		if (strncmp(rec.key.name1, buffer, MXKEY) != 0)
			break;

		/* print the record */
		prec();
	}
}

void byboth()
{
	printf("Name : ");
	fgets(buffer, MXINPUT, stdin);
	rpad(buffer, MXKEY);
	strncpy(rec.key.name2, buffer, MXKEY);

	printf("Cuisine : ");
	fgets(buffer, MXINPUT, stdin);
	rpad(buffer, MXKEY);
	strncpy(rec.key.cuisine2, buffer, MXKEY);

	/* read record (only one as must be unique) and check status */

	setgraphmode(VGAHI);

	if((status = kread(UNIT, 1, (char *)&rec.key, (char *)&rec.data)) == K_NSR)
		return;
	else if(status != K_OK)
	{
		fprintf(stderr, "%s: knext returned %s\n", progname, errtext[status]);
		exit(1);
	}

	/* print the record */
	prec();
}

void all()
{
	memset(rec.key.name2, 0, MXKEY);
	memset(rec.key.cuisine2, 0, MXKEY);

	for(;;)
	{
		if((status = knext(UNIT, 1, (char *)&rec.key, (char *)&rec.data)) == K_NSR)
		{
			printf("Hit any key to continue...");
			getch();
			return;
		}
		if(status != K_OK)
		{
			fprintf(stderr, "%s: knext returned %s\n", progname, errtext[status]);
			exit(1);
		}

		/* print the record */
		printf("%*.*s %*.*s\n", MXKEY, MXKEY, rec.key.name1, MXKEY, MXKEY, rec.key.cuisine1);
	}
}

main(int argc, char *argv[])
{
	int	keys,
			keylen[KF_MXKY],
			rlen,
			gdriver,
			gmode;

	progname = argv[0];
	if(argc != 1)
	{
		fprintf(stderr, "Usage: %s\n", progname);
		exit(1);
	}

	/* initialise database */
	keys = 2;
	keylen[0] = MXKEY*2;
	keylen[1] = MXKEY*2;
	rlen = sizeof(data_t);

	/* open database */
	status = kopen(UNIT, "ml.dat", KF_UPDT, &keys, keylen, &rlen);
	if(status != K_OK)
	{
		fprintf(stderr, "%s: kopen returned %d\n", progname, status);
		exit(1);
	}

	registerbgidriver(EGAVGA_driver);
	gdriver = DETECT;
	initgraph(&gdriver, &gmode, "");

	if(graphresult() != grOk)
	{
		fprintf(stderr, "Error initialising graphics\n");
		exit(gdriver);
	}
	setbkcolor(BLACK);

	if((img_buf = malloc(imagesize(1, 1, 100, 100))) == NULL)
	{
		fprintf(stderr, "ml_ouput: out of memory\n");
		exit(1);
	}

	for(;;)
	{
		restorecrtmode();
		clrscr();
		printf("1. Select by cuisine\n");
		printf("2. Select by name\n");
		printf("3. Select by both\n");
		printf("4. Select all\n");
		printf("\nEnter selection : ");

		if(fgets(buffer, MXINPUT, stdin) == NULL)
			break;

		switch (buffer[0])
		{
		case '1':
			bycuisine();
			break;
		case '2':
			byname();
			break;
		case '3':
			byboth();
			break;
		case '4':
			all();
			break;
		default:
			restorecrtmode();
			clrscr();
			exit(0);
		}
	}
}
