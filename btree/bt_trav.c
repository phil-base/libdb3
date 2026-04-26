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

void traverse(int fd, int ksize, int64_t ao, void (*fn)(int, int64_t));

void bt_traverse(int fd, int64_t bh_off, void (*fn)(int, int64_t))
{
	bt_head_t bt_head = {0};

	fr_read(fd, bh_off, &bt_head, BT_HEAD_SZ);

	traverse(fd, bt_head.ksize, bt_head.root, fn);
}

void traverse(int fd, int ksize, int64_t ao, void (*fn)(int, int64_t))
{
	int i;
	page_t a;

	if(ao == 0)
		return;

	fr_read(fd, ao, &a, PAGE_SZ(ksize));

	traverse(fd, ksize, a.p0, fn);
	for(i = 0; i < a.n_page; i++)
	{
		(*fn)(fd, a.e[i].offset);
		traverse(fd, ksize, a.e[i].p, fn);
	}
}


