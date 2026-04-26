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

int bt_eqkey(int fd, int64_t bh_off, void *key, int64_t *data)
{
	fr_read(fd, bh_off, &bt_head, BT_HEAD_SZ);

	return eqkey(fd, bt_head.ksize, bt_head.root, key, data);
}

int eqkey(int fd, int ksize, int64_t ao, void *key, int64_t *data)
{
	int     status;
	int     k, l, r;
	int64_t qo;

	if(ao == 0)
		return K_NSR;

	fr_read(fd, ao, &pg_a, PAGE_SZ(ksize));

	for(l = 1, r = pg_a.n_page; r >= l;)
	{
		k = (l + r) / 2;

		status = bt_keycmp(key, P_KEY(ksize, pg_a.key, k - 1), ksize);

		if(status == BT_LT)
			r = k - 1;

		else if(status == BT_GT)
			l = k + 1;

		else	/* status == BT_EQ */
		{
			*data = pg_a.e[k - 1].offset;
			return K_OK;
		}
	}

	qo = (r == 0) ? pg_a.p0 : pg_a.e[r - 1].p;

	return eqkey(fd, ksize, qo, key, data);
}
