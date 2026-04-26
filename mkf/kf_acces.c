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

#include <inttypes.h>
#include	"mkf.h"

int kf_access(int unit, int keyno, void *key, void *buff, int (*accessmode)())
{
	int     status;
	int64_t offset;

#ifdef  UNIX
	kf_dataulk(unit);
	kf_indxlk(unit, KF_RDLK);
#endif  /* UNIX */

#ifdef	DEBUG
	fprintf(stderr, "KF_ACCES: keyno = %d, tree header = %" PRId64 ", RLEN=%d\n", keyno, BH_OFF(keyno), RLEN);
#endif	/* DEBUG */

	if((status = (*accessmode)(DB, BH_OFF(keyno), KEY(key, keyno), &offset)) != K_OK)
	{
#ifdef  UNIX
		kf_indxlk(unit, KF_OFF);
#endif  /* UNIX */
#ifdef DEBUG
		fprintf(stderr, "kf_access: function call returned %d\n", status);
#endif
		return status;
	}

	OFFSET = offset + KTOTLEN;

	/* read in the full key and data record */
	fr_read(DB, offset, key, KTOTLEN);
	fr_read(DB, OFFSET, buff, RLEN);


#ifdef  UNIX
	kf_indxlk(unit, KF_OFF);
#endif	/* UNIX */

	return K_OK;
}
