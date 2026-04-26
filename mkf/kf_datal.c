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

#include	"mkf.h"

int kf_datalk(int unit, void *buff, int lockmode, int64_t offset)
{
#ifdef  UNIX
	struct flock	lock;

	/* unlock */
	kf_dataulk(unit);

	/* lock */
	lock.l_type = F_WRLCK;
	lock.l_whence = 0;
	lock.l_start = OFFSET = offset;
	lock.l_len = RLEN;
	lock.l_pid = getpid();

	if (MODE != KF_READ)
	if (fcntl(DB, lockmode, &lock) == -1)
		return K_RIU;
#endif  /* UNIX */

	if(buff != NULL)
		fr_read(DB, offset, buff, RLEN);

#ifdef  UNIX
	LOCKED = IS_LOCKED;
#endif  /* UNIX */

	return K_OK;
}
