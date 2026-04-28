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

/*
** Simple RLE compression for use with ML
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ERROR 33
#define BTCOMP 98
#define RLECOMP 57

unsigned char	table[16];
unsigned char	num_in_table;

unsigned char add_char(char c)
{
	unsigned char i;

	for(i = 0; i < num_in_table; i++)
		if(table[i] == c)
			break;

	if(i == num_in_table)
	{
		if(num_in_table == 16)
			return ERROR;

		table[num_in_table++] = c;
	}

	return i;
}

int compress(unsigned char *source, unsigned char *dest, int s_size)
{
	int 	tsize,
			csize,
			i;
	unsigned int	b;
	unsigned char	j;
	unsigned char *tmp = (unsigned char *)malloc(s_size);
	unsigned char buff[4096];

	if(tmp == NULL)
	{
		fprintf(stderr, "compress: out of memory\n");
		exit(-1);
	}

	num_in_table = 0;
	memset(table, 0, 16);

	for(tsize = b = i = 0; i < s_size; i++, b++)
	{
		if((j = add_char(source[i])) == ERROR || b == 8192)
		{
			if(b > 40)
			{
				tmp[tsize++] = BTCOMP;
				memcpy(&tmp[tsize], table, 16);
				tsize += 16;
				tmp[tsize++] = ((b >> 8) & 0xff);
				tmp[tsize++] = (b & 0xff);
				memcpy(&tmp[tsize], buff, (b + 1) / 2);
				tsize += (b + 1) / 2;
			}

			else
				for(b = i - b; b < i; b++)
				{
					if(source[b] == BTCOMP || source[b] == BTCOMP - 1)
						tmp[tsize++] = BTCOMP - 1;
					tmp[tsize++] = source[b];
				}

			num_in_table = 0;
			memset(table, 0, 16);
			b = 0;
			buff[0] = 0;
			buff[0] |= (add_char(source[i]) << 4) & 0xf0;
		}
		else if(b % 2)
		{
			buff[b / 2] &= 0xf0;
			buff[b / 2] |= j & 0x0f;
		}
		else
		{
			buff[b / 2] &= 0x0f;
			buff[b / 2] |= (j << 4) & 0xf0;
		}
	}

	if(b > 70)
	{
		tmp[tsize++] = BTCOMP;
		memcpy(&tmp[tsize], table, 16);
		tsize += 16;
		tmp[tsize++] = ((b >> 8) & 0xff);
		tmp[tsize++] = (b & 0xff);
		memcpy(&tmp[tsize], buff, (b + 1) / 2);
		tsize += (b + 1) / 2;
	}

	else
		for(b = i - b; b < i; b++)
		{
			if(source[b] == BTCOMP || source[b] == BTCOMP - 1)
				tmp[tsize++] = BTCOMP - 1;
			tmp[tsize++] = source[b];
		}

	for(csize = i = 0; i < tsize; i++)
	{
		for(j = 0; j < RLECOMP - 1 && i + j < tsize && tmp[i + j] == tmp[i + j + 1];)
			j++;

		if(++j > 3)
		{
			dest[csize++] = RLECOMP;
			dest[csize++] = tmp[i];
			dest[csize++] = j;
			i += j - 1;
		}

		else if(tmp[i] == RLECOMP - 1 || tmp[i] == RLECOMP)
		{
			dest[csize++] = RLECOMP - 1;
			dest[csize++] = tmp[i];
		}

		else
			dest[csize++] = tmp[i];
	}

	free(tmp);
	return csize;
}

int uncompress(unsigned char *source, unsigned char *dest, int s_size)
{
	int 	usize,
			tsize,
			j,
			i;
	unsigned int	b;
	unsigned char *tmp = (unsigned char *)malloc(4 * s_size);
	unsigned char t;

	if(tmp == NULL)
	{
		fprintf(stderr, "uncompress: out of memory\n");
		exit(-1);
	}

	for(tsize = i = 0; i < s_size; i++)
		switch(source[i])
		{
		case RLECOMP:
			memset(&tmp[tsize], source[i + 1], source[i + 2]);
			tsize += source[i + 2];
			i += 2;
			break;

		case RLECOMP - 1:
			tmp[tsize++] = source[++i];
			break;

		default:
			tmp[tsize++] = source[i];
			break;
		}

	for(usize = i = 0; i < tsize; i++)
		switch(tmp[i])
		{
		case BTCOMP:
			memcpy(table, &tmp[++i], 16);
			i += 16;
			b = (tmp[i++] << 8) & 0xff00;
			b |= tmp[i++];

			if(b > 8192)
			{
				fprintf(stderr, "compress: internal error\n");
				exit(1);
			}

			for(j = 0; j < b; j++)
			{
				t = tmp[i + (j / 2)];

				if(j % 2)
					dest[usize++] = table[t & 0xf];
				else
					dest[usize++] = table[(t >> 4) & 0x0f];
			}
			i += (b - 1) / 2;
			break;

		case BTCOMP - 1:
			dest[usize++] = tmp[++i];
			break;

		default:
			dest[usize++] = tmp[i];
			break;
		}

	free(tmp);
	return usize;
}
