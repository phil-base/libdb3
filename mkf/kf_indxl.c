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

/*
 *	Locks the index file by locking the control block, as there
 *		is no reason to lock parts of the file
 *	Locks using either read or write locks
 *	Uses the FCNTL calls to implement locking
 *	Waits for locks where the block is already locked
 */
int	kf_indxlk(unit, mode)
int	unit;
int	mode;
{
#ifdef  UNIX
	struct flock    lock;

	switch (mode)
	{
	case KF_RDLK:
		lock.l_type = F_WRLCK;
		break;
	case KF_WRLK:
		lock.l_type = F_RDLCK;
		break;
	case KF_OFF:
		lock.l_type = F_UNLCK;
		break;
	default:
		fprintf(stderr, "kf_indxlk: unknown mode\n");
		exit(1);
	}

	lock.l_whence = 0;
	lock.l_start = INDXHEAD;
	lock.l_len = INDXHEAD_SZ;
	lock.l_pid = getpid();

	if(fcntl(DB, F_SETLKW, &lock) == -1)
	{
		fprintf("kf_indxlk: fcntl failed\n");
		exit(1);
	}
#endif  /* UNIX */
}
