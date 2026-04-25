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

#include	"free.h" 

long fr_find(int fd, unsigned int blen)
{
	static long	found;
	static long fl;
	static info_t itemp;

	/* are we in a hurry ? */
	if(!(_fr_mode & FR_LOADFAST))
	{
		/* find free block */
		fr_read(fd, (fl = 0L), &fr_info, sizeof fr_info);

		while((found = fr_info.next) != 0L)
		{
			fr_read(fd, fr_info.next, &fr_info, sizeof fr_info);
			if(fr_info.size >= blen)
			{
				fr_read(fd, fl, &itemp, sizeof fr_info);
				itemp.next = fr_info.next;
				fr_write(fd, fl, &itemp, sizeof fr_info);

				fr_fill(fd, found, '\0', blen);
				return found;
			}
			fl = found;
		}
	}

	/* OK, so we have to go to the EOF */
	if((found = lseek(fd, 0L, 2)) == -1L)
	{
		ErrorMsg("fr_find: lseek");
		exit(1);
	}

	/* write nulls to change EOF */
	fr_fill(fd, found, '\0', blen);
	return found;
}
