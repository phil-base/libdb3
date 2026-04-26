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

int bt_remove(int fd, int ksize, int64_t ao, int64_t po, int k, bt_ctx_t *ctx)
{
	int64_t qo;
	int     mp;

	fr_read(fd, po, &ctx->p, PAGE_SZ(ksize));
	mp = ctx->p.n_page;
	qo = ctx->p.e[mp - 1].p;

	if(qo != 0)
	{
		if(bt_remove(fd, ksize, ao, qo, k, ctx) == B_SPLIT)
			return bt_underflow(fd, ksize, po, qo, mp, ctx);

		else
			return K_OK;
	}

	else
	{
		fr_read(fd, ao, &ctx->a, PAGE_SZ(ksize));

		ctx->p.e[mp - 1].p = ctx->a.e[k - 1].p;
		ctx->a.e[k - 1] = ctx->p.e[mp - 1];
		bt_keycp(ctx->a.key, k - 1, ctx->p.key, mp - 1, ksize);
		ctx->p.n_page--;

		fr_write(fd, po, &ctx->p, PAGE_SZ(ksize));
		fr_write(fd, ao, &ctx->a, PAGE_SZ(ksize));

		return (ctx->p.n_page < MN_PAGE) ? B_SPLIT : K_OK;
	}
}
