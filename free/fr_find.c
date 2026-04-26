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

#include	<unistd.h>
#include	"free.h"

int64_t fr_find(int fd, unsigned int blen)
{
	int64_t found;
	int64_t fl;
	info_t  head;
	info_t  itemp;

	/* scan the free list for a block large enough */
	fr_read(fd, (fl = 0), &head, sizeof head);

	while((found = head.next) != 0)
	{
		fr_read(fd, head.next, &head, sizeof head);
		if(head.size >= blen)
		{
			fr_read(fd, fl, &itemp, sizeof itemp);
			itemp.next = head.next;
			fr_write(fd, fl, &itemp, sizeof itemp);

			fr_fill(fd, found, '\0', blen);
			return found;
		}
		fl = found;
	}

	/* no suitable free block — append at EOF */
	if((found = lseek(fd, 0L, SEEK_END)) == (off_t)-1)
		ErrorMsg("fr_find: lseek");

	fr_fill(fd, found, '\0', blen);
	return found;
}
