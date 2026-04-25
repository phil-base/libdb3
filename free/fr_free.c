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
#include	"free.h"

void fr_free(int fd, long offset, unsigned int blen)
{
	/* check block to be freed > minimum size */
	if (blen < sizeof fr_info)
	{
		ErrorMsg("fr_free: block too small to be freed");
		exit(1);
	}

	/* read free block information from start of file */
	fr_read(fd, 0L, &fr_info, sizeof fr_info);

	/* write free block info into new free block */
	fr_info.size = blen;
	fr_write(fd, offset, &fr_info, sizeof fr_info);

	/* new free block as first free block */
	fr_info.next = offset;
	fr_write(fd, 0L, &fr_info, sizeof fr_info);
}
