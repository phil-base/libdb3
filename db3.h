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

#include <stdint.h>

/* Version info */
#define VERSION 1
#define SUB_VER 4

/* internal limits */
#define KF_MXKY     5
#define KF_MXKYLN   128

/* open modes */
#define KF_READ     0
#define KF_CREAT    1
#define KF_UPDT     2

/* return codes */
#define K_OK    0   /* success */
#define K_NRS   1   /* no record selected */
#define K_NSR   2   /* no such record */
#define K_RIU   3   /* record in use (locked) */
#define K_NSF   4   /* no such file / open failed */
#define K_UIU   5   /* unit in use */
#define K_RE    6   /* record exists (duplicate key) */
#define K_INV   9   /* invalid argument */
#define K_VER   10  /* database version mismatch */

/*
** Error callback — called on fatal I/O errors before aborting.
** The handler MUST NOT return; if it does, abort() is called.
** The default behaviour (no handler set) is: perror(msg) then abort().
*/
typedef void (*db3_error_fn)(const char *msg);
void db3_set_error_handler(db3_error_fn fn);

/* Internal fatal-error sink — use ErrorMsg() rather than calling directly. */
#if defined(__GNUC__) || defined(__clang__)
__attribute__((noreturn))
#endif
void _db3_fatal(const char *msg);

/* Route all internal error messages through the fatal handler. */
#define ErrorMsg(s) _db3_fatal(s)

#ifndef __cplusplus
int64_t bt_create(int fd, int ksize);
int bt_delete(int fd, int64_t bh_off, void *key);
int bt_eqkey(int fd, int64_t bh_off, void *key, int64_t *data);
int bt_gtkey(int fd, int64_t bh_off, void *key, int64_t *data);
int bt_ltkey(int fd, int64_t bh_off, void *key, int64_t *data);
int bt_insert(int fd, int64_t bh_off, void *key, int64_t *offset);
void bt_traverse(int fd, int64_t bh_off, void (*fn)(int, int64_t));

void fr_close(int fd);
void fr_fill(int fd, int64_t offset, char filler, unsigned int blen);
int64_t fr_find(int fd, unsigned int blen);
void fr_free(int fd, int64_t offset, unsigned int blen);
int fr_open(char *name, int flags);
void fr_read(int fd, int64_t offset, void *buf, unsigned int blen);
void fr_write(int fd, int64_t offset, void *buf, unsigned int blen);
int64_t fr_zero(void);

void kclose(int unit);
int kdelete(int unit, int keyno, void *key);
int kcheck(int unit);
int kinsert(int unit, void *key, void *buff);
int knext(int unit, int keyno, void *key, void *buff);
int knextkey(int unit, int keyno, void *key);
int kopen(int unit, char *filnam, int mode, int32_t *keys, int32_t *keylen, int32_t *reclen);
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

int64_t tx_write(int fd, int64_t offset, char *buf);
char *tx_read(int fd, int64_t offset, char *buf);
void tx_free(int fd, int64_t offset);

#else
extern "C" int64_t bt_create(int fd, int ksize);
extern "C" int bt_delete(int fd, int64_t bh_off, void *key);
extern "C" int bt_eqkey(int fd, int64_t bh_off, void *key, int64_t *data);
extern "C" int bt_gtkey(int fd, int64_t bh_off, void *key, int64_t *data);
extern "C" int bt_ltkey(int fd, int64_t bh_off, void *key, int64_t *data);
extern "C" int bt_insert(int fd, int64_t bh_off, void *key, int64_t *offset);
extern "C" void bt_traverse(int fd, int64_t bh_off, void (*fn)(int, int64_t));

extern "C" void fr_close(int fd);
extern "C" void fr_fill(int fd, int64_t offset, char filler, unsigned int blen);
extern "C" int64_t fr_find(int fd, unsigned int blen);
extern "C" void fr_free(int fd, int64_t offset, unsigned int blen);
extern "C" int fr_open(char *name, int flags);
extern "C" void fr_read(int fd, int64_t offset, void *buf, unsigned int blen);
extern "C" void fr_write(int fd, int64_t offset, void *buf, unsigned int blen);
extern "C" int64_t fr_zero(void);

extern "C" void kclose(int unit);
extern "C" int kdelete(int unit, int keyno, void *key);
extern "C" int kcheck(int unit);
extern "C" int kinsert(int unit, void *key, void *buff);
extern "C" int knext(int unit, int keyno, void *key, void *buff);
extern "C" int knextkey(int unit, int keyno, void *key);
extern "C" int kopen(int unit, char *filnam, int mode, int32_t *keys, int32_t *keylen, int32_t *reclen);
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

extern "C" int64_t tx_write(int fd, int64_t offset, char *buf);
extern "C" char *tx_read(int fd, int64_t offset, char *buf);
extern "C" void tx_free(int fd, int64_t offset);

#endif /* cplusplus */
