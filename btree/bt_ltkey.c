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
	bt_ctx_t ctx = {0};

	fr_read(fd, bh_off, &ctx.head, BT_HEAD_SZ);

	return ltkey(fd, ctx.head.ksize, ctx.head.root, key, data, &ctx);
}

int ltkey(int fd, int ksize, int64_t ao, void *key, int64_t *data, bt_ctx_t *ctx)
{
	int     c, l, r;
	int     status;
	int64_t qo;

	if(ao == 0)
		return K_NSR;

	fr_read(fd, ao, &ctx->a, PAGE_SZ(ksize));
	for(l = 1, r = ctx->a.n_page; r >= l;)
	{
		c = (l + r) / 2;
		if(((status = bt_keycmp(key, P_KEY(ksize, ctx->a.key, c - 1), ksize))
			== BT_LT) || (status == BT_EQ))
			r = c - 1;

		if((status == BT_GT) || (status == BT_EQ))
			l = c + 1;
	}

	if(l - r > 1)
	{
		if(c > 1)
		{
			if(ctx->a.e[c - 2].p != 0)
			{
				fr_read(fd, ctx->a.e[c - 1].p, &ctx->a, PAGE_SZ(ksize));
				while(ctx->a.e[ctx->a.n_page - 1].p != 0)
					fr_read(fd, ctx->a.e[ctx->a.n_page - 1].p, &ctx->a, PAGE_SZ(ksize));
				*data = ctx->a.e[ctx->a.n_page - 1].offset;
				bt_keycp(key, 0, ctx->a.key, ctx->a.n_page - 1, ksize);
			}

			else
			{
				*data = ctx->a.e[c - 2].offset;
				bt_keycp(key, 0, ctx->a.key, c - 2, ksize);
			}

			return K_OK;
		}

		if(ctx->a.p0 != 0)
		{
			fr_read(fd, ctx->a.p0, &ctx->a, PAGE_SZ(ksize));
			while(ctx->a.e[ctx->a.n_page - 1].p != 0)
				fr_read(fd, ctx->a.e[ctx->a.n_page - 1].p, &ctx->a, PAGE_SZ(ksize));
			*data = ctx->a.e[ctx->a.n_page - 1].offset;
			bt_keycp(key, 0, ctx->a.key, ctx->a.n_page - 1, ksize);

			return K_OK;
		}

		else
			return K_NSR;
	}

	if(r == 0)
		qo = ctx->a.p0;
	else
		qo = ctx->a.e[r - 1].p;

	if(((status = ltkey(fd, ksize, qo, key, data, ctx)) != K_OK) && (r > 0))
	{
		fr_read(fd, ao, &ctx->a, PAGE_SZ(ksize));
		*data = ctx->a.e[r - 1].offset;
		bt_keycp(key, 0, ctx->a.key, r - 1, ksize);

		return K_OK;
	}

	else
		return status;
}
