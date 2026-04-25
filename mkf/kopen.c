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

#ifdef WINDOWS
#include <time.h>

extern HANDLE AppInstance;

BOOL FAR PASCAL BaseLogoFunc(HWND hDlg, WORD wMsg, WORD wParam, DWORD lParam)
{
	if(wMsg == WM_INITDIALOG)
		PostMessage(hDlg, WM_COMMAND, 0, 0L);
	else if(wMsg == WM_COMMAND)
	{
		time_t start = time(NULL);
		while(time(NULL) < start + 2)
			Yield();
		EndDialog(hDlg, 0);
	}
	return 0;
}
#endif /* WINDOWS */

int kopen(int unit, char *filnam, int mode, long *keys, long *keylen, long *reclen)
{
	int		i;
	int		openflags;

#ifdef WINDOWS
	static shown = FALSE;

	if(!shown)
	{
		DialogBox(AppInstance, "BaseLogo", 0, BaseLogoFunc);
		shown = TRUE;
	}
#endif /* WINDOWS */

	/*
	** Check that *keys < KF_MXKY
	** and that all key lengths are < KF_MXKYLN
	*/

	if(mode == KF_CREAT)
	{
		if(*keys > KF_MXKY)
		{
			char buf[128];

			sprintf(buf, "kopen: internal limit number of %d keys exceeded (%d)\n", KF_MXKY, *keys);
			ErrorMsg(buf);
			exit(1);
		}

		for(i = 0; i < *keys; i++)
		{
			if(keylen[i] > KF_MXKYLN)
			{
				ErrorMsg("kopen: internal limit on key length exceeded\n");
				exit(1);
			}

			else if(!keylen[i] || !(*reclen))
			{
				ErrorMsg("kopen: record or key length not set\n");
				exit(1);
			}
		}
	}

	if(DB != 0)
		return K_UIU;

	switch (MODE = mode)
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
		ErrorMsg("kopen: unknown mode\n");
		exit(1);
	}

	DB = fr_open(filnam, openflags);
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
			char buf[128];

			sprintf(buf, "kopen: different database versions (%ld.%ld)\n", version.id, version.sub_ver);
			ErrorMsg(buf);
			exit(1);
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
