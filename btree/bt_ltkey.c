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

#include "btree.h"

int bt_ltkey(int fd, int64_t bh_off, void *key, int64_t *data)
{
	fr_read(fd, bh_off, &bt_head, BT_HEAD_SZ);

	return ltkey(fd, bt_head.ksize, bt_head.root, key, data);
}

int	ltkey(int fd, int ksize, int64_t ao, void *key, int64_t *data)
{
	int     c, l, r;
	int     status;
	int64_t qo;

	if(ao == 0)
		return K_NSR;

	fr_read(fd, ao, &pg_a, PAGE_SZ(ksize));
	for(l = 1, r = pg_a.n_page; r >= l;)
	{
		c = (l + r) / 2;
		if(((status = bt_keycmp(key, P_KEY(ksize, pg_a.key, c - 1), ksize))
			== BT_LT) || (status == BT_EQ))
			r = c - 1;

		if((status == BT_GT) || (status == BT_EQ))
			l = c + 1;
	}

	if(l - r > 1)
	{
		if(c > 1)
		{
			if(pg_a.e[c - 2].p != 0)
			{
				fr_read(fd, pg_a.e[c - 1].p, &pg_a, PAGE_SZ(ksize));
				while(pg_a.e[pg_a.n_page - 1].p != 0)
					fr_read(fd, pg_a.e[pg_a.n_page - 1].p, &pg_a, PAGE_SZ(ksize));
				*data = pg_a.e[pg_a.n_page - 1].offset;
				bt_keycp(key, 0, pg_a.key, pg_a.n_page - 1, ksize);
			}

			else
			{
				*data = pg_a.e[c - 2].offset;
				bt_keycp(key, 0, pg_a.key, c - 2, ksize);
			}

			return K_OK;
		}

		if(pg_a.p0 != 0)
		{
			fr_read(fd, pg_a.p0, &pg_a, PAGE_SZ(ksize));
			while(pg_a.e[pg_a.n_page - 1].p != 0)
				fr_read(fd, pg_a.e[pg_a.n_page - 1].p, &pg_a, PAGE_SZ(ksize));
			*data = pg_a.e[pg_a.n_page - 1].offset;
			bt_keycp(key, 0, pg_a.key, pg_a.n_page - 1, ksize);

			return K_OK;
		}

		else
			return K_NSR;
	}

	if(r == 0)
		qo = pg_a.p0;
	else
		qo = pg_a.e[r - 1].p;

	if(((status = ltkey(fd, ksize, qo, key, data)) != K_OK) && (r > 0))
	{
		fr_read(fd, ao, &pg_a, PAGE_SZ(ksize));
		*data = pg_a.e[r - 1].offset;
		bt_keycp(key, 0, pg_a.key, r - 1, ksize);

		return K_OK;
	}

	else
		return status;
}
