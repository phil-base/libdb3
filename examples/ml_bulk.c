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
#include	<graphics.h>
#include	<conio.h>
#include	<mem.h>
#include	"db3.h"

#include	"ml.h"

int compress(unsigned char *source, unsigned char *dest, int s_size);
void make_pic(rec_t *rec);
void rpad(char *s, long len);
void trimnl(char *s);

char	*bit1[]	=
{
	"Bee ",
	"Cee ",
	"Dee ",
	"Fee ",
	"Gee ",
/*	"Hee ",
	"Jee ",
	"Kee ",
	"Lee ",
	"Mee ",
*/	0,
};

char	*bit2[]	=
{
	"Boo ",
	"Coo ",
	"Doo ",
	"Foo ",
	"Goo ",
/*	"Hoo ",
	"Joo ",
	"Koo ",
	"Loo ",
	"Moo ",
*/	0,
};

char	*bit3[]	=
{
	"Bie ",
	"Cie ",
	"Die ",
	"Fie ",
	"Gie ",
/*	"Hie ",
	"Jie ",
	"Kie ",
	"Lie ",
	"Mie ",
*/	0,
};

char	*bit4[]	=
{
	"Indian",
	"Italian",
	"French",
	"Chinese",
/*	"American",
	"German",
	"Seafood",
	"Fondue",
	"Thai",
	"Japanese",
*/	0,
};

void trimnl(char *s)
{
	char	*p;

	for(p = s; *p; ++p)
		if (*p == '\n')
		{
			*p = '\0';
			return;
		}
	return;
}

void rpad(char *s, long len)
{
	trimnl(s);
	while (strlen(s) < len)
		strcat(s, " ");
}

void make_pic(rec_t *rec)
{
	void	*gbuf, *cbuf;
	int	chimney = rand() % 2,
			smoke	 = rand() % 3,
			door = rand() % 2,
			window = rand() % 2,
			sun = rand() % 2,
			tree = rand() % 4,
			bird1 = rand() % 3,
			bird2 = rand() % 2,
			isize,
			csize;

	cleardevice();
	setfillstyle(SOLID_FILL, EGA_LIGHTBLUE);
	bar(1, 1, 100, 89);
	setfillstyle(SOLID_FILL, EGA_GREEN);
	bar(1, 90, 100, 100);

	setfillstyle(SOLID_FILL, EGA_LIGHTGRAY);
	bar(20, 60, 50, 89);

	setcolor(EGA_RED);
	line(15, 65, 35, 45);
	line(35, 45, 55, 65);
	line(20, 60, 50, 60);
	setfillstyle(SOLID_FILL, EGA_RED);
	floodfill(35, 55, EGA_RED);

	if(chimney)
	{
		setfillstyle(SOLID_FILL, EGA_DARKGRAY);
		bar(45, 43, 48, 56);

		if(smoke)
		{
			setcolor(EGA_WHITE);
			arc(46, 38, 90, 270, 5);
			arc(46, 32, 90, 270, 5);
		}
	}
	else
		smoke = 0;

	if(door)
	{
		setfillstyle(SOLID_FILL, EGA_BROWN);
		bar(25, 88, 31, 73);
		setfillstyle(SOLID_FILL, EGA_BLACK);
		setcolor(EGA_BLACK);
		fillellipse(29, 81, 1, 1);
	}

	if(window)
	{
		setfillstyle(SOLID_FILL, EGA_WHITE);
		bar(37, 65, 45, 73);
		setcolor(EGA_BLACK);
		rectangle(37, 65, 45, 73);
		line(37, 69, 45, 69);
		line(41, 65, 41, 73);
	}

	if(sun)
	{
		setcolor(EGA_YELLOW);
		setfillstyle(SOLID_FILL, EGA_YELLOW);
		fillellipse(80, 20, 8, 8);
	}

	if(tree)
	{
		int points[] = {68, 68, 80, 68, 74, 42, 68, 68};

		setfillstyle(SOLID_FILL, EGA_BROWN);
		bar(72, 88, 76, 68);
		setcolor(EGA_GREEN);
		setfillstyle(SOLID_FILL, EGA_GREEN);
		fillpoly(4, points);
	}

	if(bird1)
	{
		setcolor(EGA_WHITE);
		ellipse(17, 30, 0, 180, 4, 2);
		ellipse(24, 30, 0, 180, 4, 2);
	}

	if(bird2)
	{
		setcolor(EGA_WHITE);
		ellipse(20, 36, 0, 180, 4, 2);
		ellipse(27, 36, 0, 180, 4, 2);
	}

	isize = imagesize(1, 1, 100, 100);
	gbuf = malloc(isize);
	cbuf = malloc(isize);

	if(gbuf == NULL || cbuf == NULL)
	{
		fprintf(stderr, "make_pic: out of memory\n");
		exit(-1);
	}

	getimage(1, 1, 100, 100, gbuf);
	csize = compress(gbuf, cbuf, isize);

	if(csize > MXIMAGE)
	{
		fprintf(stderr, "Image too large - %d\n", csize);
		exit(-1);
	}
	else
		memcpy(rec->data.image, cbuf, csize);
	rec->data.size = csize;

	sprintf(rec->data.text, "Restaurant has:\n");
	if(chimney)
		strcat(rec->data.text, "a chimney\n");
	if(smoke)
		strcat(rec->data.text, "smoke\n");
	if(door)
		strcat(rec->data.text, "a door\n");
	if(window)
		strcat(rec->data.text, "a window\n");
	if(tree)
		strcat(rec->data.text, "trees\n");
	if((bird1 > 0) ^ bird2)
		strcat(rec->data.text, "a bird\n");
	else if(bird1)
		strcat(rec->data.text, "birds\n");

	gotoxy(1, 15);
	printf("Image size: %d, compressed size: %d\n", isize, csize);
	printf(rec->data.text);

	free(gbuf);
	free(cbuf);
}

int main(int argc, char *argv[])
{
	int		i, j, k, l;

	int		status,
				gdriver, gmode;
	char		*progname;
	char		line[MXINPUT];

	int		keys;
	int		keylen[KF_MXKY];
	int		rlen;

	rec_t	rec;

	long	from;
	long	count;

	progname = argv[0];
	if(argc != 1)
	{
		fprintf(stderr, "Usage: %s\n", progname);
		exit(1);
	}

	srand((unsigned)time(NULL));

	registerbgidriver(EGAVGA_driver);
	gdriver = DETECT;
	initgraph(&gdriver, &gmode, "");

	if((i = graphresult()) != grOk)
	{
		fprintf(stderr, "Error initialising graphics: %d\n", i);
		exit(gdriver);
	}
	setbkcolor(BLACK);

	/* start the clock */
	from = time(NULL);

	/* initialise database */
	keys = 2;
	keylen[0] = MXKEY*2;
	keylen[1] = MXKEY*2;
	rlen = sizeof(data_t);

	/* open database */
	status = kopen(UNIT, "ml.dat", KF_CREAT, &keys, keylen, &rlen);
	if (status != K_OK)
	{
		fprintf(stderr, "%s: kopen returned %d\n", progname, status);
		exit(1);
	}

	count = 0L;
	for(i = 0; bit1[i]; ++i)
		for(j = 0; bit2[j]; ++j)
			for(k = 0; bit3[k]; ++k)
				for(l = 0; bit4[l]; ++l, ++count)
				{
					strcpy(line, "");
					strcat(line, bit1[i]);
					strcat(line, bit2[j]);
					strcat(line, bit3[k]);
					rpad(line, MXKEY);

					strncpy(rec.key.name1, line, MXKEY);
					strncpy(rec.key.name2, line, MXKEY);

					strcpy(line, bit4[l]);
					rpad(line, MXKEY);

					strncpy(rec.key.cuisine1, line, MXKEY);
					strncpy(rec.key.cuisine2, line, MXKEY);

					make_pic(&rec);

					status = kinsert(UNIT, (char *)&rec.key, (char *)&rec.data);
					if(status != K_OK)
					{
						printf("%*.*s %*.*s (%ld)\n",
								MXKEY, MXKEY, rec.key.name1,
								MXKEY, MXKEY, rec.key.cuisine1,
								count);
						fprintf(stderr, "%s: kinsert returned %s\n",
								progname, errtext[status]);
						exit(1);
					}
				}

	restorecrtmode();
	clrscr();
	printf("That all took %ld seconds\n", time(NULL) - from);

	return 0;
}
