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

int bt_underflow(int fd, int ksize, int64_t co, int64_t ao, int s)
{
	int     i, k, mb, mc;
	int64_t bo;

	fr_read(fd, ao, &pg_a, PAGE_SZ(ksize));
	fr_read(fd, co, &pg_c, PAGE_SZ(ksize));

	mc = pg_c.n_page;

	if(s < mc)
	{
		++s;
		fr_read(fd, (bo = pg_c.e[s - 1].p), &pg_b, PAGE_SZ(ksize));
		mb = pg_b.n_page;
		k = (mb - MN_PAGE + 1) / 2;

		pg_a.e[MN_PAGE - 1] = pg_c.e[s - 1];
		bt_keycp(pg_a.key, MN_PAGE - 1, pg_c.key, s - 1, ksize);
		pg_a.e[MN_PAGE - 1].p = pg_b.p0;

		if(k > 0)
		{
			for(i = 0; i < k - 1; i++)
			{
				pg_a.e[i + MN_PAGE] = pg_b.e[i];
				bt_keycp(pg_a.key, i + MN_PAGE, pg_b.key, i, ksize);
			}

			pg_c.e[s - 1] = pg_b.e[k - 1];
			bt_keycp(pg_c.key, s - 1, pg_b.key, k - 1, ksize);
			pg_c.e[s - 1].p = bo;

			pg_b.p0 = pg_b.e[k - 1].p;
			mb -= k;

			for(i = 0; i < mb; i++)
			{
				pg_b.e[i] = pg_b.e[i + k];
				bt_keycp(pg_b.key, i, pg_b.key, i + k, ksize);
			}

			pg_b.n_page = mb;
			pg_a.n_page = MN_PAGE - 1 + k;

			fr_write(fd, ao, &pg_a, PAGE_SZ(ksize));
			fr_write(fd, co, &pg_c, PAGE_SZ(ksize));
			fr_write(fd, bo, &pg_b, PAGE_SZ(ksize));
			return K_OK;
		}

		else
		{
			for(i = 0; i < MN_PAGE; i++)
			{
				pg_a.e[i + MN_PAGE] = pg_b.e[i];
				bt_keycp(pg_a.key, i + MN_PAGE, pg_b.key, i, ksize);
			}

			for(i = s - 1; i < mc - 1; i++)
			{
				pg_c.e[i] = pg_c.e[i + 1];
				bt_keycp(pg_c.key, i, pg_c.key, i + 1, ksize);
			}

			pg_a.n_page = MN_PAGE * 2;
			pg_b.n_page = 0;
			pg_c.n_page--;

			fr_write(fd, ao, &pg_a, PAGE_SZ(ksize));
			fr_write(fd, co, &pg_c, PAGE_SZ(ksize));
			fr_free(fd, bo, PAGE_SZ(ksize));
			return (pg_c.n_page < MN_PAGE) ? B_SPLIT : K_OK;
		}
	}

	else
	{
		fr_read(fd, (bo = ((s < 2) ? pg_c.p0 : pg_c.e[s - 2].p)), &pg_b, PAGE_SZ(ksize));

		mb = pg_b.n_page + 1;
		k = (mb - MN_PAGE) / 2;

		if(k > 0)
		{
			for(i = MN_PAGE - 2; i >= 0; i--)
			{
				pg_a.e[i + k] = pg_a.e[i];
				bt_keycp(pg_a.key, i + k, pg_a.key, i, ksize);
			}

			pg_a.e[k - 1] = pg_c.e[s - 1];
			bt_keycp(pg_a.key, k - 1, pg_c.key, s - 1, ksize);
			pg_a.e[k - 1].p = pg_a.p0;
			mb -= k;

			for(i = k - 2; i >= 0; i--)
			{
				pg_a.e[i] = pg_b.e[i + mb];
				bt_keycp(pg_a.key, i, pg_b.key, i + mb, ksize);
			}

			pg_a.p0 = pg_b.e[mb - 1].p;
			bt_keycp(pg_c.key, s - 1, pg_b.key, mb - 1, ksize);
			pg_c.e[s - 1] = pg_b.e[mb - 1];
			pg_c.e[s - 1].p = ao;
			pg_b.n_page = mb - 1;
			pg_a.n_page = MN_PAGE - 1 + k;

			fr_write(fd, ao, &pg_a, PAGE_SZ(ksize));
			fr_write(fd, co, &pg_c, PAGE_SZ(ksize));
			fr_write(fd, bo, &pg_b, PAGE_SZ(ksize));
			return K_OK;
		}

		else
		{
			pg_b.e[mb - 1] = pg_c.e[s - 1];
			bt_keycp(pg_b.key, mb - 1, pg_c.key, s - 1, ksize);
			pg_b.e[mb - 1].p = pg_a.p0;

			for(i = 0; i < MN_PAGE - 1; i++)
			{
				pg_b.e[i + mb] = pg_a.e[i];
				bt_keycp(pg_b.key, i + mb, pg_a.key, i, ksize);
			}

			pg_b.n_page = MN_PAGE * 2;
			pg_c.n_page = mc - 1;
			pg_a.n_page = 0;

			fr_write(fd, bo, &pg_b, PAGE_SZ(ksize));
			fr_write(fd, co, &pg_c, PAGE_SZ(ksize));
			fr_free(fd, ao, PAGE_SZ(ksize));
			return (pg_c.n_page < MN_PAGE) ? B_SPLIT : K_OK;
		}
	}
}
