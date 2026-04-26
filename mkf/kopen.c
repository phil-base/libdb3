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

#include	"mkf.h"
#include	<fcntl.h>
#include	<sys/types.h>
#include	<sys/stat.h>

int kopen(int unit, char *filnam, int mode, int32_t *keys, int32_t *keylen, int32_t *reclen)
{
	int		i;
	int		openflags;

	if(mode == KF_CREAT)
	{
		if(*keys > KF_MXKY)
			return K_INV;

		for(i = 0; i < *keys; i++)
		{
			if(keylen[i] > KF_MXKYLN)
				return K_INV;

			if(!keylen[i] || !(*reclen))
				return K_INV;
		}
	}

	if(DB != 0)
		return K_UIU;

	switch (mode)
	{
	case KF_READ:
		openflags = O_RDONLY;
		break;

	case KF_CREAT:
		openflags = O_RDWR|O_CREAT|O_EXCL|O_TRUNC;
		break;

	case KF_UPDT:
		openflags = O_RDWR;
		break;

	default:
		return K_INV;
	}

	MODE = mode;
	DB = fr_open(filnam, openflags);
	if(DB < 0)
	{
		DB = 0;
		return K_NSF;
	}

	if(mode == KF_CREAT)
	{
		version.id = VERSION;
		version.sub_ver = SUB_VER;
		fr_write(DB, VER_OFF, &version, VER_SZ);
		fr_fill(DB, DATAHEAD, '\0', DATAHEAD_SZ);

		RLEN = datahead.reclen = *reclen;
		KEYS = datahead.keys = *keys;

		for(i = 0; i < KEYS; i++)
		{
			KLEN(i) = datahead.keylen[i] = keylen[i];
			BH_OFF(i) = datahead.bh_off[i] = bt_create(DB, KLEN(i));
		}
		fr_write(DB, DATAHEAD, &datahead, DATAHEAD_SZ);
	}
	else
	{
		fr_read(DB, VER_OFF, &version, VER_SZ);
		if(version.id != VERSION || version.sub_ver != SUB_VER)
		{
			fr_close(DB);
			DB = 0;
			return K_VER;
		}

		fr_read(DB, DATAHEAD, &datahead, DATAHEAD_SZ);
		*reclen = RLEN = datahead.reclen;
		*keys = KEYS = datahead.keys;
		for(i = 0; i < KEYS; i++)
		{
			keylen[i] = KLEN(i) = datahead.keylen[i];
			BH_OFF(i) = datahead.bh_off[i];
		}
	}

	return K_OK;
}
