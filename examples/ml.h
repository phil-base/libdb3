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

#define	UNIT	1

#define	MXINPUT	80
#define	MXDESC	200
#define	MXIMAGE	2300
#define	MXKEY	16

#define	MXTEXT	9
char	*errtext[] =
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

typedef struct key_t		key_t;
typedef struct data_t	data_t;
typedef struct rec_t		rec_t;

struct key_t
{
	char	name1[MXKEY];		/* members comprising key 1 */
	char	cuisine1[MXKEY];

	char	cuisine2[MXKEY];	/* members comprising key 2 (reversed) */
	char	name2[MXKEY];
};

struct data_t
{
	int				size;
	unsigned char	image[MXIMAGE];
	char				text[MXDESC];
};

struct rec_t
{
	key_t	key;
	data_t	data;
};
