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

int bt_underflow(int fd, int ksize, int64_t co, int64_t ao, int s, bt_ctx_t *ctx)
{
	int     i, k, mb, mc;
	int64_t bo;

	fr_read(fd, ao, &ctx->a, PAGE_SZ(ksize));
	fr_read(fd, co, &ctx->c, PAGE_SZ(ksize));

	mc = ctx->c.n_page;

	if(s < mc)
	{
		++s;
		fr_read(fd, (bo = ctx->c.e[s - 1].p), &ctx->b, PAGE_SZ(ksize));
		mb = ctx->b.n_page;
		k = (mb - MN_PAGE + 1) / 2;

		ctx->a.e[MN_PAGE - 1] = ctx->c.e[s - 1];
		bt_keycp(ctx->a.key, MN_PAGE - 1, ctx->c.key, s - 1, ksize);
		ctx->a.e[MN_PAGE - 1].p = ctx->b.p0;

		if(k > 0)
		{
			for(i = 0; i < k - 1; i++)
			{
				ctx->a.e[i + MN_PAGE] = ctx->b.e[i];
				bt_keycp(ctx->a.key, i + MN_PAGE, ctx->b.key, i, ksize);
			}

			ctx->c.e[s - 1] = ctx->b.e[k - 1];
			bt_keycp(ctx->c.key, s - 1, ctx->b.key, k - 1, ksize);
			ctx->c.e[s - 1].p = bo;

			ctx->b.p0 = ctx->b.e[k - 1].p;
			mb -= k;

			for(i = 0; i < mb; i++)
			{
				ctx->b.e[i] = ctx->b.e[i + k];
				bt_keycp(ctx->b.key, i, ctx->b.key, i + k, ksize);
			}

			ctx->b.n_page = mb;
			ctx->a.n_page = MN_PAGE - 1 + k;

			fr_write(fd, ao, &ctx->a, PAGE_SZ(ksize));
			fr_write(fd, co, &ctx->c, PAGE_SZ(ksize));
			fr_write(fd, bo, &ctx->b, PAGE_SZ(ksize));
			return K_OK;
		}

		else
		{
			for(i = 0; i < MN_PAGE; i++)
			{
				ctx->a.e[i + MN_PAGE] = ctx->b.e[i];
				bt_keycp(ctx->a.key, i + MN_PAGE, ctx->b.key, i, ksize);
			}

			for(i = s - 1; i < mc - 1; i++)
			{
				ctx->c.e[i] = ctx->c.e[i + 1];
				bt_keycp(ctx->c.key, i, ctx->c.key, i + 1, ksize);
			}

			ctx->a.n_page = MN_PAGE * 2;
			ctx->b.n_page = 0;
			ctx->c.n_page--;

			fr_write(fd, ao, &ctx->a, PAGE_SZ(ksize));
			fr_write(fd, co, &ctx->c, PAGE_SZ(ksize));
			fr_free(fd, bo, PAGE_SZ(ksize));
			return (ctx->c.n_page < MN_PAGE) ? B_SPLIT : K_OK;
		}
	}

	else
	{
		fr_read(fd, (bo = ((s < 2) ? ctx->c.p0 : ctx->c.e[s - 2].p)), &ctx->b, PAGE_SZ(ksize));

		mb = ctx->b.n_page + 1;
		k = (mb - MN_PAGE) / 2;

		if(k > 0)
		{
			for(i = MN_PAGE - 2; i >= 0; i--)
			{
				ctx->a.e[i + k] = ctx->a.e[i];
				bt_keycp(ctx->a.key, i + k, ctx->a.key, i, ksize);
			}

			ctx->a.e[k - 1] = ctx->c.e[s - 1];
			bt_keycp(ctx->a.key, k - 1, ctx->c.key, s - 1, ksize);
			ctx->a.e[k - 1].p = ctx->a.p0;
			mb -= k;

			for(i = k - 2; i >= 0; i--)
			{
				ctx->a.e[i] = ctx->b.e[i + mb];
				bt_keycp(ctx->a.key, i, ctx->b.key, i + mb, ksize);
			}

			ctx->a.p0 = ctx->b.e[mb - 1].p;
			bt_keycp(ctx->c.key, s - 1, ctx->b.key, mb - 1, ksize);
			ctx->c.e[s - 1] = ctx->b.e[mb - 1];
			ctx->c.e[s - 1].p = ao;
			ctx->b.n_page = mb - 1;
			ctx->a.n_page = MN_PAGE - 1 + k;

			fr_write(fd, ao, &ctx->a, PAGE_SZ(ksize));
			fr_write(fd, co, &ctx->c, PAGE_SZ(ksize));
			fr_write(fd, bo, &ctx->b, PAGE_SZ(ksize));
			return K_OK;
		}

		else
		{
			ctx->b.e[mb - 1] = ctx->c.e[s - 1];
			bt_keycp(ctx->b.key, mb - 1, ctx->c.key, s - 1, ksize);
			ctx->b.e[mb - 1].p = ctx->a.p0;

			for(i = 0; i < MN_PAGE - 1; i++)
			{
				ctx->b.e[i + mb] = ctx->a.e[i];
				bt_keycp(ctx->b.key, i + mb, ctx->a.key, i, ksize);
			}

			ctx->b.n_page = MN_PAGE * 2;
			ctx->c.n_page = mc - 1;
			ctx->a.n_page = 0;

			fr_write(fd, bo, &ctx->b, PAGE_SZ(ksize));
			fr_write(fd, co, &ctx->c, PAGE_SZ(ksize));
			fr_free(fd, ao, PAGE_SZ(ksize));
			return (ctx->c.n_page < MN_PAGE) ? B_SPLIT : K_OK;
		}
	}
}
