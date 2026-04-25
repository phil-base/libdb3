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

/*
** Public Function declarations for DB3 Library
*/

/* Version info */
#define VERSION 1L
#define SUB_VER 3L

/* internal limits */
#define KF_MXKY     5
#define KF_MXKYLN       128

/* open modes */
#define KF_READ         0
#define KF_CREAT                1
#define KF_UPDT         2

/* return codes */
#define K_OK    0
#define K_NRS   1
#define K_NSR   2
#define K_RIU   3
#define K_NSF   4
#define K_UIU   5
#define K_RE    6

#ifdef WINDOWS
#include <windows.h>
#define ErrorMsg(s) MessageBox(0, s, "DB3 Internal Error", MB_OK | MB_ICONHAND)
extern HANDLE AppInstance;

#else
#define ErrorMsg(s) perror(s)
#endif /* WINDOWS */

#ifndef __cplusplus
long bt_create(int fd, int ksize);
int bt_delete(int fd, long bh_off, void *key);
int bt_eqkey(int fd, long bh_off, void *key, long *data);
int bt_gtkey(int fd, long bh_off, void *key, long *data);
int bt_ltkey(int fd, long bh_off, void *key, long *data);
int bt_insert(int fd, long bh_off, void *key, long *offset);
void bt_traverse(int fd, long bh_off, void (*fn)(int, long));

void fr_close(int fd);
void fr_fill(int fd, long offset, char filler, unsigned int blen);
long fr_find(int fd, unsigned int blen);
void fr_free(int fd, long offset, unsigned int blen);
int fr_open(char *name, int flags);
void fr_read(int fd, long offset, void *buf, unsigned int blen);
void fr_write(int fd, long offset, void *buf, unsigned int blen);
long fr_zero(void);

void kclose(int unit);
int kdelete(int unit, int keyno, void *key);
int kcheck(int unit);
int kinsert(int unit, void *key, void *buff);
int knext(int unit, int keyno, void *key, void *buff);
int knextkey(int unit, int keyno, void *key);
int kopen(int unit, char *filnam, int mode, long *keys, long *keylen, long *reclen);
int kprev(int unit, int keyno, void *key, void *buff);
int kread(int unit, int keyno, void *key, void *buff);
int kseekkey(int unit, int keyno, void *key);
int ktrydelete(int unit, int keyno, void *key);
int ktrynext(int unit, int keyno, void *key, void *buff);
int ktryprev(int unit, int keyno, void *key, void *buff);
int ktryread(int unit, int keyno, void *key, void *buff);
void kunlock(int unit);
int kwrite(int unit, void *buff);
int ktraverse(int unit, int keyno, void (*_fn)(const void *));

long tx_write(int fd, long offset, char *buf);
char *tx_read(int fd, long offset, char *buf);
void tx_free(int fd, long offset);

#else
extern "C" long bt_create(int fd, int ksize);
extern "C" int bt_delete(int fd, long bh_off, void *key);
extern "C" int bt_eqkey(int fd, long bh_off, void *key, long *data);
extern "C" int bt_gtkey(int fd, long bh_off, void *key, long *data);
extern "C" int bt_ltkey(int fd, long bh_off, void *key, long *data);
extern "C" int bt_insert(int fd, long bh_off, void *key, long *offset);
extern "C" void bt_traverse(int fd, long bh_off, void (*fn)(int, long));

extern "C" void fr_close(int fd);
extern "C" void fr_fill(int fd, long offset, char filler, unsigned int blen);
extern "C" long fr_find(int fd, unsigned int blen);
extern "C" void fr_free(int fd, long offset, unsigned int blen);
extern "C" int fr_open(char *name, int flags);
extern "C" void fr_read(int fd, long offset, void *buf, unsigned int blen);
extern "C" void fr_write(int fd, long offset, void *buf, unsigned int blen);
extern "C" long fr_zero(void);

extern "C" void kclose(int unit);
extern "C" int kdelete(int unit, int keyno, void *key);
extern "C" int kcheck(int unit);
extern "C" int kinsert(int unit, void *key, void *buff);
extern "C" int knext(int unit, int keyno, void *key, void *buff);
extern "C" int knextkey(int unit, int keyno, void *key);
extern "C" int kopen(int unit, char *filnam, int mode, int *keys, int *keylen, int *reclen);
extern "C" int kprev(int unit, int keyno, void *key, void *buff);
extern "C" int kread(int unit, int keyno, void *key, void *buff);
extern "C" int kseekkey(int unit, int keyno, void *key);
extern "C" int ktrydelete(int unit, int keyno, void *key);
extern "C" int ktrynext(int unit, int keyno, void *key, void *buff);
extern "C" int ktryprev(int unit, int keyno, void *key, void *buff);
extern "C" int ktryread(int unit, int keyno, void *key, void *buff);
extern "C" void kunlock(int unit);
extern "C" int kwrite(int unit, void *buff);
extern "C" int ktraverse(int unit, int keyno, void (*_fn)(const void *));

extern "C" long tx_write(int fd, long offset, char *buf);
extern "C" char *tx_read(int fd, long offset, char *buf);
extern "C" void tx_free(int fd, long offset);

#endif /* cplusplus */
