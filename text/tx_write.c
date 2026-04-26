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
#include <string.h>

int64_t tx_write(int fd, int64_t offset, char *buf)
{
	int64_t new_offset;
	int     blen;
	int     len;

	/* init */
	blen = strlen(buf);

	/* find new database area if required */
	if(offset == 0)	/* new string */
		new_offset = fr_find(fd, blen + sizeof(int));
	else
	{
		fr_read(fd, offset, &len, sizeof(int));
		if(len != blen)
		{
			fr_free(fd, offset, len + sizeof(int));
			new_offset = fr_find(fd, blen + sizeof(int));
		}
		else
			new_offset = offset;
	}

	/* write the record */
	fr_write(fd, new_offset, &blen, sizeof(int));
	fr_write(fd, new_offset + (int64_t)sizeof(int), buf, blen);

	return new_offset;
}
