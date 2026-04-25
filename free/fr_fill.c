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
#include <string.h>
#include	"free.h"

void fr_fill(int fd, long offset, char filler, unsigned int blen)
{
	void	*p;

	if((p = malloc(blen)) == NULL)
	{
		ErrorMsg("fr_fill: out of memory");
		exit(1);
	}
	(void)memset(p, filler, blen);

	if(lseek(fd, offset, 0) == -1)
	{
		ErrorMsg("fr_fill: lseek");
		exit(1);
	}
	if(write(fd, p, blen) != blen)
	{
		ErrorMsg("fr_fill: write");
		exit(1);
	}

	(void)free(p);
}
