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

int bt_insert(int fd, int64_t bh_off, void *key, int64_t *offset)
{
	item_t	v;
	int		status;
	char		key_buf[KF_MXKYLN];

	fr_read(fd, bh_off, &bt_head, BT_HEAD_SZ);
	v.offset = *offset;
	v.p = 0;

	bt_keycp(key_buf, 0, key, 0, bt_head.ksize);

	if((status = bt_search(fd, bt_head.ksize, bt_head.root, key_buf, &v)) == B_SPLIT)
	{
#ifdef	DEBUG
		{
			int pw;
			fprintf(stderr, "ksize=%d offset=%" PRId64 " - new_record\n", bt_head.ksize, bh_off);
			for(pw = 0; pw < bt_head.ksize; ++pw)
				fprintf(stderr, "%d ", key_buf[pw]);
			fprintf(stderr, "\n");
		}
#endif	/* DEBUG */

		pg_a.n_page = 1;
		pg_a.p0 = bt_head.root;
		pg_a.e[0] = v;
		bt_keycp(pg_a.key, 0, key_buf, 0, bt_head.ksize);
		bt_head.root = (int64_t)fr_find(fd, PAGE_SZ(bt_head.ksize));
		fr_write(fd, bt_head.root, &pg_a, PAGE_SZ(bt_head.ksize));
		fr_write(fd, bh_off, &bt_head, BT_HEAD_SZ);

		return K_OK;
	}
	else
		return status;
}

int	bt_search(int fd, int ksize, int64_t ao, void *key, item_t *v)
{
	int	i,
			c,
			l,
			r,
			status;
	int64_t qo;
	char    key_buf[KF_MXKYLN];
	item_t  u;

	if(ao == 0)
		return B_SPLIT;

	fr_read(fd, ao, &pg_a, PAGE_SZ(ksize));

	for(l = 1, r = pg_a.n_page; r >= l;)
	{
		c = (l + r) / 2;
		status = bt_keycmp(key, P_KEY(ksize, pg_a.key, c - 1), ksize);

		if(status == BT_EQ)
		{
/* This is a serious error in MKF, but is handled by kinsert */
/*
			ErrorMsg("bt_search: Tried to add a record with an existing key\n");
			exit(-1);
*/
			return K_RE;
		}

		else if(status == BT_LT)
			r = c - 1;

		else if(status == BT_GT)
			l = c + 1;
	}

	qo = (r == 0) ? pg_a.p0 : pg_a.e[r - 1].p;
	u = *v;

	if((status = bt_search(fd, ksize, qo, key, &u)) == B_SPLIT)
	{
		fr_read(fd, ao, &pg_a, PAGE_SZ(ksize));

		if(pg_a.n_page < MN_PAGE * 2)
		{
			++pg_a.n_page;

			for(i = pg_a.n_page; i >= r + 2; i--)
			{
				pg_a.e[i - 1] = pg_a.e[i - 2];
				bt_keycp(pg_a.key, i - 1, pg_a.key, i - 2, ksize);
			}

			pg_a.e[r] = u;
			bt_keycp(pg_a.key, r, key, 0, ksize);

			fr_write(fd, ao, &pg_a, PAGE_SZ(ksize));
			return K_OK;
		}

		if(r <= MN_PAGE)
		{
			if(r == MN_PAGE)
				*v = u;

			else
			{
				*v = pg_a.e[MN_PAGE - 1];
				bt_keycp(key_buf, 0, pg_a.key, MN_PAGE - 1, ksize);

				for(i = MN_PAGE; i >= r + 2; i--)
				{
					pg_a.e[i - 1] = pg_a.e[i - 2];
					bt_keycp(pg_a.key, i - 1, pg_a.key, i - 2, ksize);
				}

				pg_a.e[r] = u;
				bt_keycp(pg_a.key, r, key, 0, ksize);
				bt_keycp(key, 0, key_buf, 0, ksize);
			}

			for(i = 0; i < MN_PAGE; i++)
			{
				pg_b.e[i] = pg_a.e[i + MN_PAGE];
				bt_keycp(pg_b.key, i, pg_a.key, i + MN_PAGE, ksize);
			}
		}

		else
		{
			r -= MN_PAGE;
			*v = pg_a.e[MN_PAGE];
			bt_keycp(key_buf, 0, pg_a.key, MN_PAGE, ksize);

			for(i = 1; i < r; i++)
			{
				pg_b.e[i - 1] = pg_a.e[i + MN_PAGE];
				bt_keycp(pg_b.key, i - 1, pg_a.key, i + MN_PAGE, ksize);
			}

			pg_b.e[r - 1] = u;
			bt_keycp(pg_b.key, r - 1, key, 0, ksize);
			bt_keycp(key, 0, key_buf, 0, ksize);

			for(i = r; i < MN_PAGE; i++)
			{
				pg_b.e[i] = pg_a.e[i + MN_PAGE];
				bt_keycp(pg_b.key, i, pg_a.key, i + MN_PAGE, ksize);
			}
		}

		pg_a.n_page = pg_b.n_page = MN_PAGE;
		pg_b.p0 = v->p;

		fr_write(fd, ao, &pg_a, PAGE_SZ(ksize));
		fr_write(fd, (v->p = (int64_t)fr_find(fd, PAGE_SZ(ksize))), &pg_b, PAGE_SZ(ksize));
		return B_SPLIT;
	}

	return status;
}
