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
	long p;					/* offset of page greater than this item */
	long offset;			/* offset of data this item points to */
};

struct indx_t
{
	int		n_page;				/* number on page */
	long		p0;					/* offset of page before this one */
	item_t	e[2 * MN_PAGE];
	char		key[2 * MN_PAGE * KF_MXKYLN];
};

/* BTREE Header structure defines */

typedef struct bt_head_t	bt_head_t;

struct bt_head_t
{
	int	ksize;
	long	root;
};


/* externs */
extern page_t		pg_a;
extern page_t		pg_b;
extern page_t		pg_c;
extern page_t		pg_p;
extern bt_head_t	bt_head;

/* defines to save code density */
#define	P_KEY(ks, key, i)					(&(((char *)(key))[(i) * (ks)]))
#define	bt_keycp(k1, n1, k2, n2, ks)	memcpy(P_KEY(ks, k1, n1), P_KEY(ks, k2, n2), ks)
#define	PAGE_KLEN(ks)                 (2 * MN_PAGE * (ks))
#define	PAGE_SZ(ks)							(int)(sizeof(page_t) - 2 * MN_PAGE * (KF_MXKYLN - (ks)))
#define	BT_HEAD_SZ							sizeof(bt_head_t)
#define	ITEM_SZ								sizeof(item_t)

#ifndef __cplusplus
int bt_del(int fd, int ksize, long ao, void *key);
int bt_remove(int fd, int ksize, long ao, long po, int k);
int bt_underflow(int fd, int ksize, long co, long ao, int s);
int eqkey(int fd, int ksize, long ao, void *key, long *data);
int gtkey(int fd, int ksize, long ao, void *key, long *data);
int next(int fd, int ksize, int c, void *key, long *data);
int bt_keycmp(char *k1, char *k2, int keylen);
int bt_search(int fd, int ksize, long ao, void *key, item_t *v);
int ltkey(int fd, int ksize, long ao, void *key, long *data);
void bt_traverse(int fd, long bh_off, void (*fn)(int, long));

#else
extern "C" int bt_del(int fd, int ksize, long ao, void *key);
extern "C" int bt_remove(int fd, int ksize, long ao, long po, int k);
extern "C" int bt_underflow(int fd, int ksize, long co, long ao, int s);
extern "C" int eqkey(int fd, int ksize, long ao, void *key, long *data);
extern "C" int gtkey(int fd, int ksize, long ao, void *key, long *data);
extern "C" int next(int fd, int ksize, int c, void *key, long *data);
extern "C" int bt_keycmp(char *k1, char *k2, int keylen);
extern "C" int bt_search(int fd, int ksize, long ao, void *key, item_t *v);
extern "C" int ltkey(int fd, int ksize, long ao, void *key, long *data);
extern "C" void bt_traverse(int fd, long bh_off, void (*fn)(int, long));

#endif /* __cplusplus */
#endif /* BTREE_H */
