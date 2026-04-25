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

#include	<fcntl.h>
#include	<sys/stat.h>
#include	"free.h"

info_t	fr_info;
int		_fr_mode;

int fr_open(char *name, int flags)
{
	int	tfd;

	if(flags & O_CREAT)
	{
		if((tfd = creat(name, 0600)) == -1)
		{
			ErrorMsg("fr_open: creat");
			exit(1);
		}
		fr_write(tfd, 0L, &fr_info, sizeof fr_info);
		close(tfd);
	}

	if((tfd = open(name, O_RDWR)) == -1)
	{
		ErrorMsg("fr_open: open");
		exit(1);
	}
	return tfd;
}
