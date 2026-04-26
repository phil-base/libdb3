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

#ifndef MKF_H
#define MKF_H

#define KF_SETLKW	0
/* #define F_SETLK	1 */

#include    <stdio.h>
#include    <fcntl.h>
#include    <stdint.h>
#include    <stdlib.h>
#include    <string.h>
#include    <unistd.h>
#include    "db3.h"

struct version_t
{
	int32_t id;
	int32_t sub_ver;
};

/* return codes for kcheck */
#define	IS_LOCKED	7
#define	NOT_LOCKED	8

/* unit vars */
#define	MXUNITS	17
struct _KF_UNITS
{
	int     file;
	int     mode;

	int32_t keys;
	int32_t keylen[KF_MXKY];
	int32_t reclen;
	int64_t bh_off[KF_MXKY];

	int64_t offset;
	int     locked;
};

/* data header record — written directly to disk; fields are host-endian */
struct _DATAHEAD
{
	int32_t reclen;
	int32_t keys;
	int32_t keylen[KF_MXKY];
	int64_t bh_off[KF_MXKY];
};

/* externs */
extern struct version_t	version;
extern struct _KF_UNITS kf_units[];
extern struct _DATAHEAD datahead;

/* defines to save code density */
#define	DB				(kf_units[unit].file)
#define	RLEN			(kf_units[unit].reclen)
#define	KEYS			(kf_units[unit].keys)
#define	KLEN(x)		(kf_units[unit].keylen[x])
#define	BH_OFF(x)	(kf_units[unit].bh_off[x])
#define	OFFSET		(kf_units[unit].offset)
#define	LOCKED		(kf_units[unit].locked)
#define	MODE			(kf_units[unit].mode)

#define	KEY(x, y)	((void *)(&((char *)x)[kf_keysz(unit, (y))]))
#define	KTOTLEN		(kf_keysz(unit, KEYS))
#define	KF_KEYSZ		(KF_MXKY * KF_MXKYLN)

#define	VER_SZ		(sizeof version)
#define	DATAHEAD_SZ	(sizeof datahead)
#define	VER_OFF		(fr_zero())
#define	DATAHEAD		(VER_OFF + VER_SZ)

#ifndef __cplusplus
unsigned int kf_keysz(int unit, int keyno);
int kf_access(int unit, int keyno, void *key, void *buff, int (*accessmode)());
int kf_datalk(int unit, void *buff, int lockmode, int64_t offset);
int kf_dataulk(int unit);
int ktraverse(int unit, int keyno, void (*fn)(const void *));
#else
extern "C" unsigned int kf_keysz(int unit, int keyno);
extern "C" int kf_access(int unit, int keyno, void *key, void *buff, int (*accessmode)());
extern "C" int kf_datalk(int unit, void *buff, int lockmode, int64_t offset);
extern "C" int kf_dataulk(int unit);
extern "C" int ktraverse(int unit, int keyno, void (*fn)(const void *));
#endif /* __cpluscplus */

#endif /* MKF_H */
