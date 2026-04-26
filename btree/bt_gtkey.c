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

#include <inttypes.h>
#include "btree.h"

int bt_gtkey(int fd, int64_t bh_off, void *key, int64_t *data)
{
	int 	ksize;

#ifdef FASTNEXT
	int	status, l, r, c;
	static char    key_buf[KF_MXKYLN] = "";
	static int     last_fd = -1;
	static int64_t last_bh_off = -1;
#endif /* FASTNEXT */

	fr_read(fd, bh_off, &bt_head, BT_HEAD_SZ);
	ksize = bt_head.ksize;

#ifdef FASTNEXT
	/*
	** Check if we've still got the last page
	*/

	if(last_fd == fd && last_bh_off == bh_off
		&& !memcmp(pg_a.key, key_buf, PAGE_KLEN(ksize)))
		for(l = 1, r = pg_a.n_page; r >= l;)
		{
			c = (l + r) / 2;

			if((status = bt_keycmp(key, P_KEY(ksize, pg_a.key, c - 1), ksize))
				== BT_EQ)
			{
				if(next(fd, ksize, c, key_buf, data) == K_OK)
				{
					bt_keycp(key, 0, key_buf, 0, ksize);
					memcpy(key_buf, pg_a.key, ksize);
					return K_OK;
				}
				else
					break;
			}

			else if(status == BT_LT)
				r = c - 1;

			if(status == BT_GT)
				l = c + 1;
		}

	if((status = gtkey(fd, ksize, bt_head.root, key, data)) == K_OK)
	{
		last_bh_off = bh_off;
		last_fd = fd;
		memcpy(key_buf, pg_a.key, ksize);
	}
	else
	{
		last_bh_off = -1;

		last_fd = -1;
		*key_buf = 0;
	}
	return status;
#else /* NOT FASTNEXT */
	return gtkey(fd, ksize, bt_head.root, key, data);
#endif /* FASTNEXT */
}

int gtkey(int fd, int ksize, int64_t ao, void *key, int64_t *data)
{
	int     c, l, r, m;
	int     status;
	int64_t qo;

	if(ao == 0)
		return K_NSR;

#ifdef DEBUG
	fprintf(stderr, "gtkey: ksize=%d, page_off=%" PRId64 ", data=%" PRId64 "\n", ksize, ao, *data);
#endif /* DEBUG */

	fr_read(fd, ao, &pg_a, PAGE_SZ(ksize));

	m = pg_a.n_page;

	for(l = 1, r = m; r >= l;)
	{
		c = (l + r) / 2;
		if(((status = bt_keycmp(key, P_KEY(ksize, pg_a.key, c - 1), ksize))
			== BT_LT) || (status == BT_EQ))
			r = c - 1;

		if((status == BT_GT) || (status == BT_EQ))
			l = c + 1;
	}

	if(l - r > 1)
		return next(fd, ksize, c, key, data);

	qo = (r == 0) ? pg_a.p0 : pg_a.e[r - 1].p;

	if(((status = gtkey(fd, ksize, qo, key, data)) != K_OK) && (l <= m))
	{
		fr_read(fd, ao, &pg_a, PAGE_SZ(ksize));
		*data = pg_a.e[l - 1].offset;
		bt_keycp(key, 0, pg_a.key, l - 1, ksize);
		return K_OK;
	}

	return status;
}

int next(int fd, int ksize, int c, void *key, int64_t *data)
{
	if((c == pg_a.n_page) && (pg_a.e[c - 1].p == 0))
		return K_NSR;

	else if(pg_a.e[c - 1].p != 0)
	{
		fr_read(fd, pg_a.e[c - 1].p, &pg_a, PAGE_SZ(ksize));
		while(pg_a.p0 != 0)
			fr_read(fd, pg_a.p0, &pg_a, PAGE_SZ(ksize));

		bt_keycp(key, 0, pg_a.key, 0, ksize);
		*data = pg_a.e[0].offset;
	}

	else
	{
		bt_keycp(key, 0, pg_a.key, c, ksize);
		*data = pg_a.e[c].offset;
	}

	return K_OK;
}
