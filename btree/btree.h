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

#ifndef BTREE_H
#define BTREE_H

#include	<fcntl.h>
#include	<stdint.h>
#include	<stdlib.h>
#include	<string.h>
#include	<stdio.h>

#include	"db3.h"

/* internal limits */
#define	MN_PAGE     5

/* key comparison defines */
#define	BT_GT	1
#define	BT_EQ	0
#define	BT_LT	-1

/* Internal return values */
#define B_SPLIT -1

/* BTREE+ structure defines */

typedef struct indx_t	page_t;
typedef struct item_t	item_t;

struct item_t
{
	int64_t p;       /* offset of page greater than this item */
	int64_t offset;  /* offset of data this item points to */
};

struct indx_t
{
	int     n_page;
	int64_t p0;
	item_t  e[2 * MN_PAGE];
	char    key[2 * MN_PAGE * KF_MXKYLN];
};

/* BTREE Header structure defines */

typedef struct bt_head_t	bt_head_t;

struct bt_head_t
{
	int     ksize;
	int64_t root;
};


/* Per-operation context: page buffers held on the call stack */
typedef struct bt_ctx_t bt_ctx_t;
struct bt_ctx_t {
	page_t    a, b, c, p;
	bt_head_t head;
};

/* defines to save code density */
#define	P_KEY(ks, key, i)					(&(((char *)(key))[(i) * (ks)]))
#define	bt_keycp(k1, n1, k2, n2, ks)	memcpy(P_KEY(ks, k1, n1), P_KEY(ks, k2, n2), ks)
#define	PAGE_KLEN(ks)                 (2 * MN_PAGE * (ks))
#define	PAGE_SZ(ks)							(int)(sizeof(page_t) - 2 * MN_PAGE * (KF_MXKYLN - (ks)))
#define	BT_HEAD_SZ							sizeof(bt_head_t)
#define	ITEM_SZ								sizeof(item_t)

#ifndef __cplusplus
int bt_del(int fd, int ksize, int64_t ao, void *key, bt_ctx_t *ctx);
int bt_remove(int fd, int ksize, int64_t ao, int64_t po, int k, bt_ctx_t *ctx);
int bt_underflow(int fd, int ksize, int64_t co, int64_t ao, int s, bt_ctx_t *ctx);
int eqkey(int fd, int ksize, int64_t ao, void *key, int64_t *data, bt_ctx_t *ctx);
int gtkey(int fd, int ksize, int64_t ao, void *key, int64_t *data, bt_ctx_t *ctx);
int next(int fd, int ksize, int c, void *key, int64_t *data, bt_ctx_t *ctx);
int bt_keycmp(char *k1, char *k2, int keylen);
int bt_search(int fd, int ksize, int64_t ao, void *key, item_t *v, bt_ctx_t *ctx);
int ltkey(int fd, int ksize, int64_t ao, void *key, int64_t *data, bt_ctx_t *ctx);
void bt_traverse(int fd, int64_t bh_off, void (*fn)(int, int64_t));

#else
extern "C" int bt_del(int fd, int ksize, int64_t ao, void *key, bt_ctx_t *ctx);
extern "C" int bt_remove(int fd, int ksize, int64_t ao, int64_t po, int k, bt_ctx_t *ctx);
extern "C" int bt_underflow(int fd, int ksize, int64_t co, int64_t ao, int s, bt_ctx_t *ctx);
extern "C" int eqkey(int fd, int ksize, int64_t ao, void *key, int64_t *data, bt_ctx_t *ctx);
extern "C" int gtkey(int fd, int ksize, int64_t ao, void *key, int64_t *data, bt_ctx_t *ctx);
extern "C" int next(int fd, int ksize, int c, void *key, int64_t *data, bt_ctx_t *ctx);
extern "C" int bt_keycmp(char *k1, char *k2, int keylen);
extern "C" int bt_search(int fd, int ksize, int64_t ao, void *key, item_t *v, bt_ctx_t *ctx);
extern "C" int ltkey(int fd, int ksize, int64_t ao, void *key, int64_t *data, bt_ctx_t *ctx);
extern "C" void bt_traverse(int fd, int64_t bh_off, void (*fn)(int, int64_t));

#endif /* __cplusplus */
#endif /* BTREE_H */
