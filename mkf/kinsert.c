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

#include "mkf.h"

int kinsert(int unit, void *key, void *buff)
{
	long	offset;
	int	keyno;

	kf_dataulk(unit);

	for(keyno = 0; keyno < KEYS; keyno++)
		if(bt_eqkey(DB, BH_OFF(keyno), KEY(key, keyno), &offset) == K_OK)
		{
#ifdef	DEBUG
		fprintf(stderr, "KINSERT: found keyno=%d, key=%.*s in tree %ld\n", keyno, KLEN(keyno), key, BH_OFF(keyno));
#endif	/* DEBUG */
			return K_RE;
		}

	offset = fr_find(DB, KTOTLEN + RLEN);
	fr_write(DB, offset, key, KTOTLEN);
	fr_write(DB, offset + KTOTLEN, buff, RLEN);

	for(keyno = 0; keyno < KEYS; keyno++)
	{
#ifdef	DEBUG
		fprintf(stderr, "KINSERT: key=%d into tree %ld\n", keyno, BH_OFF(keyno));
#endif	/* DEBUG */

		if(bt_insert(DB, BH_OFF(keyno), KEY(key, keyno), &offset) == K_RE)
		{
			ErrorMsg("Error: attempt to insert a record that already exists\n");
			exit(-1);
		}
	}

	return K_OK;
}
