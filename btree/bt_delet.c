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

int bt_delete(int fd, int64_t bh_off, void *key)
{
	bt_ctx_t  ctx = {0};
	bt_head_t head = {0};

	fr_read(fd, bh_off, &head, BT_HEAD_SZ);

	if(bt_del(fd, head.ksize, head.root, key, &ctx) == B_SPLIT)
	{
		fr_read(fd, head.root, &ctx.a, PAGE_SZ(head.ksize));
		if(ctx.a.n_page == 0)
		{
			fr_free(fd, head.root, PAGE_SZ(head.ksize));
			head.root = ctx.a.p0;
			fr_write(fd, bh_off, &head, BT_HEAD_SZ);
		}
		return K_OK;
	}

	return K_OK;
}

int bt_del(int fd, int ksize, int64_t ao, void *key, bt_ctx_t *ctx)
{
	int     i, k, l, r;
	int     status;
	int64_t qo;

	if(ao == 0)
		return K_NSR;

	fr_read(fd, ao, &ctx->a, PAGE_SZ(ksize));

	for(l = 1, r = ctx->a.n_page; l <= r;)
	{
		k = (l + r) / 2;

		status = bt_keycmp(key, P_KEY(ksize, ctx->a.key, k - 1), ksize);

		if((status == BT_LT) || (status == BT_EQ))
			r = k - 1;

		if((status == BT_GT) || (status == BT_EQ))
			l = k + 1;
	}

	qo = (r <= 0) ? ctx->a.p0 : ctx->a.e[r - 1].p;

	if(l - r > 1)
	{
		if(qo == 0)		/* simple case: item has no sub-tree */
		{
			--ctx->a.n_page;

			for(i = k - 1; i < ctx->a.n_page; i++)
			{
				ctx->a.e[i] = ctx->a.e[i + 1];
				bt_keycp(ctx->a.key, i, ctx->a.key, i + 1, ksize);
			}

			fr_write(fd, ao, &ctx->a, PAGE_SZ(ksize));

			return (ctx->a.n_page < MN_PAGE) ? B_SPLIT : K_OK;
		}

		else if((status = bt_remove(fd, ksize, ao, qo, k, ctx)) == B_SPLIT)
			return bt_underflow(fd, ksize, ao, qo, r, ctx);
	}
	else if((status = bt_del(fd, ksize, qo, key, ctx)) == B_SPLIT)
		return bt_underflow(fd, ksize, ao, qo, r, ctx);

	return status;
}
