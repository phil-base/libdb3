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

#include	"db3.h"
#include	<stdlib.h>
#include	<time.h>
#include	<string.h>
#include	<mem.h>

#include	"ml.h"

void trimnl(char *s)
{
	char	*p;

	for(p = s; *p; ++p)
		if(*p == '\n')
		{
			*p = '\0';
			return;
		}
	return;
}

void rpad(char *s, long len)
{
	trimnl(s);
	while(strlen(s) < len)
		strcat(s, " ");
}

int main(int argc, char *argv[])
{
	int	status;
	char	*progname;
	char	line[MXINPUT];

	int		keys;
	int		keylen[KF_MXKY];
	int		rlen;

	rec_t	rec;

	_fmode = O_BINARY;

	progname = argv[0];
	if (argc != 1)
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
	if (status != K_OK)
	{
		fprintf(stderr, "%s: kopen returned %d\n", progname, status);
		exit(1);
	}

	printf("Name : ");
	while (fgets(line, MXINPUT, stdin) != NULL)
	{
		rpad(line, MXKEY);
		strncpy(rec.key.name1, line, MXKEY);
		strncpy(rec.key.name2, line, MXKEY);

		printf("Cuisine : ");
		fgets(line, MXINPUT, stdin);
		rpad(line, MXKEY);
		strncpy(rec.key.cuisine1, line, MXKEY);
		strncpy(rec.key.cuisine2, line, MXKEY);

		printf("Text : ");
		strcpy(rec.data.text, "");
		do
		{
			fgets(line, MXINPUT, stdin);
			strcat(rec.data.text, line);
		}
			while (strlen(line) > 1);

		rec.data.image[0] = '\0';
		rec.data.size = 0;

		status = kinsert(UNIT, (char *)&rec.key, (char *)&rec.data);
		if (status != K_OK)
		{
			fprintf(stderr, "%s: kinsert returned %s\n", progname, errtext[status]);
			exit(1);
		}
		printf("Name : ");
	}
	return 0;
}
