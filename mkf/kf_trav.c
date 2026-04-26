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
 *	ktraverse() - traverse the btree, doing fn for each record
 */

static void *databuf;
static void (*fn)(const void *);
static void kfn(int fd, int64_t offset);
static int len;

int ktraverse(int unit, int keyno, void (*_fn)(const void *))
{
#ifdef  UNIX
	kf_dataulk(unit);
	kf_indxlk(unit, KF_RDLK);
#endif  /* UNIX */

#ifdef	DEBUG
	fprintf(stderr, "KF_TRAVERSE:\n");
#endif	/* DEBUG */

	fn = _fn;
	len = KTOTLEN + RLEN;
	databuf = malloc(len);
	bt_traverse(DB, BH_OFF(keyno), kfn);
	free(databuf);

#ifdef  UNIX
		kf_indxlk(unit, KF_OFF);
#endif  /* UNIX */
	return 0;
}

void kfn(int fd, int64_t offset)
{
	/* read in the full key and data record */
	fr_read(fd, offset, databuf, len);

	(*fn)(databuf);
}
