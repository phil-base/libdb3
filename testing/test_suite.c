/**
 * DB3 test suite — exercises the full public API.
 *
 * Structure: each test function uses the goto-cleanup pattern so
 * resources are released even on assertion failure.  Tests are
 * grouped by unit number so a failure in one group does not corrupt
 * another group's unit.
 *
 * Copyright (c) 2006 Base Information Systems (http://www.base.com.au)
 * MIT licence — see top of any source file for full text.
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "db3.h"

/* ------------------------------------------------------------------ */
/* Minimal test framework                                               */
/* ------------------------------------------------------------------ */

static int _n_run  = 0;
static int _n_fail = 0;

/* Jump to 'cleanup:' label, which must exist in every test function. */
#define ASSERT(cond) do { \
    if (!(cond)) { \
        fprintf(stderr, "    FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
        goto cleanup; \
    } \
} while (0)

#define ASSERT_EQ(a, b) do { \
    long long _a = (long long)(a); \
    long long _b = (long long)(b); \
    if (_a != _b) { \
        fprintf(stderr, "    FAIL %s:%d: %s (%lld) != %s (%lld)\n", \
                __FILE__, __LINE__, #a, _a, #b, _b); \
        goto cleanup; \
    } \
} while (0)

#define RUN(fn) do { \
    _n_run++; \
    fprintf(stderr, "  %-48s", #fn); \
    int _r = (fn)(); \
    fprintf(stderr, "%s\n", _r == 0 ? "OK" : "FAIL"); \
    if (_r != 0) _n_fail++; \
} while (0)

/* ------------------------------------------------------------------ */
/* Per-group unit numbers and file names (isolation between groups)    */
/* ------------------------------------------------------------------ */

#define UNIT_OPEN  2
#define UNIT_RW    3
#define UNIT_SCAN  4
#define UNIT_DEL   5
#define UNIT_MKEY  6
#define UNIT_BULK  7

#define FILE_OPEN  "ts_open.dat"
#define FILE_RW    "ts_rw.dat"
#define FILE_SCAN  "ts_scan.dat"
#define FILE_DEL   "ts_del.dat"
#define FILE_MKEY  "ts_mkey.dat"
#define FILE_BULK  "ts_bulk.dat"

/* ------------------------------------------------------------------ */
/* kopen / kclose                                                       */
/* ------------------------------------------------------------------ */

static int test_open_create(void)
{
    int     ok = 0, opened = 0;
    int32_t keys = 1, keylen = 8, rlen = 16;

    unlink(FILE_OPEN);
    ASSERT_EQ(kopen(UNIT_OPEN, FILE_OPEN, KF_CREAT, &keys, &keylen, &rlen), K_OK);
    opened = 1;

    ok = 1;
cleanup:
    if (opened) kclose(UNIT_OPEN);
    unlink(FILE_OPEN);
    return !ok;
}

static int test_open_unit_in_use(void)
{
    int     ok = 0, opened = 0;
    int32_t keys = 1, keylen = 8, rlen = 16;

    unlink(FILE_OPEN);
    ASSERT_EQ(kopen(UNIT_OPEN, FILE_OPEN, KF_CREAT, &keys, &keylen, &rlen), K_OK);
    opened = 1;
    ASSERT_EQ(kopen(UNIT_OPEN, FILE_OPEN, KF_UPDT,  &keys, &keylen, &rlen), K_UIU);

    ok = 1;
cleanup:
    if (opened) kclose(UNIT_OPEN);
    unlink(FILE_OPEN);
    return !ok;
}

static int test_open_no_such_file(void)
{
    int     ok = 0;
    int32_t keys = 1, keylen = 8, rlen = 16;

    unlink(FILE_OPEN);
    ASSERT_EQ(kopen(UNIT_OPEN, FILE_OPEN, KF_UPDT, &keys, &keylen, &rlen), K_NSF);

    ok = 1;
cleanup:
    return !ok;
}

static int test_open_reopen_roundtrip(void)
{
    int     ok = 0, opened = 0;
    int32_t keys = 1, keylen = 8, rlen = 16;

    unlink(FILE_OPEN);
    ASSERT_EQ(kopen(UNIT_OPEN, FILE_OPEN, KF_CREAT, &keys, &keylen, &rlen), K_OK);
    kclose(UNIT_OPEN);

    /* Reopen; API fills keys/keylen/rlen back from the header. */
    keys = keylen = rlen = 0;
    ASSERT_EQ(kopen(UNIT_OPEN, FILE_OPEN, KF_UPDT, &keys, &keylen, &rlen), K_OK);
    opened = 1;
    ASSERT_EQ(keys,   1);
    ASSERT_EQ(keylen, 8);
    ASSERT_EQ(rlen,  16);

    ok = 1;
cleanup:
    if (opened) kclose(UNIT_OPEN);
    unlink(FILE_OPEN);
    return !ok;
}

static int test_open_invalid_too_many_keys(void)
{
    int     ok = 0;
    int32_t keys = KF_MXKY + 1, keylen = 8, rlen = 16;

    unlink(FILE_OPEN);
    ASSERT_EQ(kopen(UNIT_OPEN, FILE_OPEN, KF_CREAT, &keys, &keylen, &rlen), K_INV);

    ok = 1;
cleanup:
    return !ok;
}

static int test_open_invalid_zero_keylen(void)
{
    int     ok = 0;
    int32_t keys = 1, keylen = 0, rlen = 16;

    unlink(FILE_OPEN);
    ASSERT_EQ(kopen(UNIT_OPEN, FILE_OPEN, KF_CREAT, &keys, &keylen, &rlen), K_INV);

    ok = 1;
cleanup:
    return !ok;
}

static int test_open_invalid_zero_rlen(void)
{
    int     ok = 0;
    int32_t keys = 1, keylen = 8, rlen = 0;

    unlink(FILE_OPEN);
    ASSERT_EQ(kopen(UNIT_OPEN, FILE_OPEN, KF_CREAT, &keys, &keylen, &rlen), K_INV);

    ok = 1;
cleanup:
    return !ok;
}

/* ------------------------------------------------------------------ */
/* kinsert / kread / kwrite                                            */
/* ------------------------------------------------------------------ */

static int test_insert_and_read(void)
{
    int     ok = 0, opened = 0;
    int32_t keys = 1, keylen = 8, rlen = 16;
    char    k[8], d[16];

    unlink(FILE_RW);
    ASSERT_EQ(kopen(UNIT_RW, FILE_RW, KF_CREAT, &keys, &keylen, &rlen), K_OK);
    opened = 1;

    memcpy(k, "AAAAAAAA", 8);
    memcpy(d, "data_record_0000", 16);
    ASSERT_EQ(kinsert(UNIT_RW, k, d), K_OK);

    memset(d, 0, sizeof d);
    ASSERT_EQ(kread(UNIT_RW, 0, k, d), K_OK);
    ASSERT(memcmp(d, "data_record_0000", 16) == 0);

    ok = 1;
cleanup:
    if (opened) kclose(UNIT_RW);
    unlink(FILE_RW);
    return !ok;
}

static int test_insert_duplicate_returns_k_re(void)
{
    int     ok = 0, opened = 0;
    int32_t keys = 1, keylen = 8, rlen = 16;
    char    k[8], d[16];

    unlink(FILE_RW);
    ASSERT_EQ(kopen(UNIT_RW, FILE_RW, KF_CREAT, &keys, &keylen, &rlen), K_OK);
    opened = 1;

    memcpy(k, "BBBBBBBB", 8);
    memset(d, 0, sizeof d);
    ASSERT_EQ(kinsert(UNIT_RW, k, d), K_OK);
    ASSERT_EQ(kinsert(UNIT_RW, k, d), K_RE);

    ok = 1;
cleanup:
    if (opened) kclose(UNIT_RW);
    unlink(FILE_RW);
    return !ok;
}

static int test_read_missing_returns_k_nsr(void)
{
    int     ok = 0, opened = 0;
    int32_t keys = 1, keylen = 8, rlen = 16;
    char    k[8], d[16];

    unlink(FILE_RW);
    ASSERT_EQ(kopen(UNIT_RW, FILE_RW, KF_CREAT, &keys, &keylen, &rlen), K_OK);
    opened = 1;

    memcpy(k, "ZZZZZZZZ", 8);
    ASSERT_EQ(kread(UNIT_RW, 0, k, d), K_NSR);

    ok = 1;
cleanup:
    if (opened) kclose(UNIT_RW);
    unlink(FILE_RW);
    return !ok;
}

static int test_kwrite_updates_data(void)
{
    int     ok = 0, opened = 0;
    int32_t keys = 1, keylen = 8, rlen = 16;
    char    k[8], d[16];

    unlink(FILE_RW);
    ASSERT_EQ(kopen(UNIT_RW, FILE_RW, KF_CREAT, &keys, &keylen, &rlen), K_OK);
    opened = 1;

    memcpy(k, "CCCCCCCC", 8);
    memcpy(d, "original_data___", 16);
    ASSERT_EQ(kinsert(UNIT_RW, k, d), K_OK);

    /* Read to position, then write new data */
    memset(d, 0, sizeof d);
    ASSERT_EQ(kread(UNIT_RW, 0, k, d), K_OK);
    memcpy(d, "updated_data____", 16);
    ASSERT_EQ(kwrite(UNIT_RW, d), K_OK);

    /* Re-read and verify the update */
    memset(d, 0, sizeof d);
    ASSERT_EQ(kread(UNIT_RW, 0, k, d), K_OK);
    ASSERT(memcmp(d, "updated_data____", 16) == 0);

    ok = 1;
cleanup:
    if (opened) kclose(UNIT_RW);
    unlink(FILE_RW);
    return !ok;
}

/* ------------------------------------------------------------------ */
/* knext / kprev — scan order                                          */
/* ------------------------------------------------------------------ */

#define N_SCAN 10

static const char scan_insert_keys[N_SCAN][8] = {
    "HHHHHHHH", "BBBBBBBB", "JJJJJJJJ", "AAAAAAAA",
    "IIIIIIII", "CCCCCCCC", "GGGGGGGG", "EEEEEEEE",
    "DDDDDDDD", "FFFFFFFF",
};

static const char scan_sorted_keys[N_SCAN][8] = {
    "AAAAAAAA", "BBBBBBBB", "CCCCCCCC", "DDDDDDDD",
    "EEEEEEEE", "FFFFFFFF", "GGGGGGGG", "HHHHHHHH",
    "IIIIIIII", "JJJJJJJJ",
};

static int test_knext_returns_sorted_order(void)
{
    int     ok = 0, opened = 0, i;
    int32_t keys = 1, keylen = 8, rlen = 8;
    char    k[8], d[8];

    unlink(FILE_SCAN);
    ASSERT_EQ(kopen(UNIT_SCAN, FILE_SCAN, KF_CREAT, &keys, &keylen, &rlen), K_OK);
    opened = 1;

    for (i = 0; i < N_SCAN; i++) {
        memcpy(k, scan_insert_keys[i], 8);
        memset(d, 0, sizeof d);
        ASSERT_EQ(kinsert(UNIT_SCAN, k, d), K_OK);
    }

    /* Scan forward from before the first key */
    memset(k, 0x00, sizeof k);
    for (i = 0; i < N_SCAN; i++) {
        ASSERT_EQ(knext(UNIT_SCAN, 0, k, d), K_OK);
        ASSERT(memcmp(k, scan_sorted_keys[i], 8) == 0);
    }
    /* One past the end */
    ASSERT_EQ(knext(UNIT_SCAN, 0, k, d), K_NSR);

    ok = 1;
cleanup:
    if (opened) kclose(UNIT_SCAN);
    unlink(FILE_SCAN);
    return !ok;
}

static int test_kprev_returns_reverse_sorted_order(void)
{
    int     ok = 0, opened = 0, i;
    int32_t keys = 1, keylen = 8, rlen = 8;
    char    k[8], d[8];

    unlink(FILE_SCAN);
    ASSERT_EQ(kopen(UNIT_SCAN, FILE_SCAN, KF_CREAT, &keys, &keylen, &rlen), K_OK);
    opened = 1;

    for (i = 0; i < N_SCAN; i++) {
        memcpy(k, scan_insert_keys[i], 8);
        memset(d, 0, sizeof d);
        ASSERT_EQ(kinsert(UNIT_SCAN, k, d), K_OK);
    }

    /* Scan backward from after the last key */
    memset(k, 0xff, sizeof k);
    for (i = N_SCAN - 1; i >= 0; i--) {
        ASSERT_EQ(kprev(UNIT_SCAN, 0, k, d), K_OK);
        ASSERT(memcmp(k, scan_sorted_keys[i], 8) == 0);
    }
    /* One before the beginning */
    ASSERT_EQ(kprev(UNIT_SCAN, 0, k, d), K_NSR);

    ok = 1;
cleanup:
    if (opened) kclose(UNIT_SCAN);
    unlink(FILE_SCAN);
    return !ok;
}

/* ------------------------------------------------------------------ */
/* kdelete                                                             */
/* ------------------------------------------------------------------ */

static int test_delete_middle_record(void)
{
    int     ok = 0, opened = 0, i;
    int32_t keys = 1, keylen = 8, rlen = 8;
    char    k[8], d[8];

    static const char *k5[] = {
        "AAAAAAAA","BBBBBBBB","CCCCCCCC","DDDDDDDD","EEEEEEEE"
    };

    unlink(FILE_DEL);
    ASSERT_EQ(kopen(UNIT_DEL, FILE_DEL, KF_CREAT, &keys, &keylen, &rlen), K_OK);
    opened = 1;

    for (i = 0; i < 5; i++) {
        memcpy(k, k5[i], 8);
        memset(d, 0, sizeof d);
        ASSERT_EQ(kinsert(UNIT_DEL, k, d), K_OK);
    }

    /* Delete the middle record */
    memcpy(k, "CCCCCCCC", 8);
    ASSERT_EQ(kdelete(UNIT_DEL, 0, k), K_OK);

    /* Verify it is gone */
    ASSERT_EQ(kread(UNIT_DEL, 0, k, d), K_NSR);

    /* Forward scan must yield the remaining 4 in order */
    static const char *remaining[] = {
        "AAAAAAAA","BBBBBBBB","DDDDDDDD","EEEEEEEE"
    };
    memset(k, 0x00, sizeof k);
    for (i = 0; i < 4; i++) {
        ASSERT_EQ(knext(UNIT_DEL, 0, k, d), K_OK);
        ASSERT(memcmp(k, remaining[i], 8) == 0);
    }
    ASSERT_EQ(knext(UNIT_DEL, 0, k, d), K_NSR);

    ok = 1;
cleanup:
    if (opened) kclose(UNIT_DEL);
    unlink(FILE_DEL);
    return !ok;
}

static int test_delete_missing_returns_k_nsr(void)
{
    int     ok = 0, opened = 0;
    int32_t keys = 1, keylen = 8, rlen = 8;
    char    k[8];

    unlink(FILE_DEL);
    ASSERT_EQ(kopen(UNIT_DEL, FILE_DEL, KF_CREAT, &keys, &keylen, &rlen), K_OK);
    opened = 1;

    memcpy(k, "ZZZZZZZZ", 8);
    ASSERT_EQ(kdelete(UNIT_DEL, 0, k), K_NSR);

    ok = 1;
cleanup:
    if (opened) kclose(UNIT_DEL);
    unlink(FILE_DEL);
    return !ok;
}

static int test_delete_all_records(void)
{
    int     ok = 0, opened = 0, i;
    int32_t keys = 1, keylen = 8, rlen = 8;
    char    k[8], d[8];

    static const char *k3[] = { "AAAAAAAA","BBBBBBBB","CCCCCCCC" };

    unlink(FILE_DEL);
    ASSERT_EQ(kopen(UNIT_DEL, FILE_DEL, KF_CREAT, &keys, &keylen, &rlen), K_OK);
    opened = 1;

    for (i = 0; i < 3; i++) {
        memcpy(k, k3[i], 8);
        memset(d, 0, sizeof d);
        ASSERT_EQ(kinsert(UNIT_DEL, k, d), K_OK);
    }

    for (i = 0; i < 3; i++) {
        memcpy(k, k3[i], 8);
        ASSERT_EQ(kdelete(UNIT_DEL, 0, k), K_OK);
    }

    /* Scan on empty tree must immediately return K_NSR */
    memset(k, 0x00, sizeof k);
    ASSERT_EQ(knext(UNIT_DEL, 0, k, d), K_NSR);

    ok = 1;
cleanup:
    if (opened) kclose(UNIT_DEL);
    unlink(FILE_DEL);
    return !ok;
}

/* ------------------------------------------------------------------ */
/* Multi-key records                                                   */
/* ------------------------------------------------------------------ */

/*
 * Key layout: key0 = 4 bytes, key1 = 8 bytes (total KTOTLEN = 12).
 * We store them as a flat 12-byte buffer.
 */
#define MK_KL0  4
#define MK_KL1  8
#define MK_RLEN 8

static int test_multi_key_independent_indexes(void)
{
    int     ok = 0, opened = 0, i;
    int32_t keys = 2, kl[2] = {MK_KL0, MK_KL1}, rlen = MK_RLEN;
    /* key buffer: key0 at [0..3], key1 at [4..11] */
    char    k[12], d[8];

    /* Records: (key0, key1) -> data
     *   ("ZZZZ", "AAAAAAAA") -> "rec_1   "
     *   ("AAAA", "ZZZZZZZZ") -> "rec_2   "
     *   ("MMMM", "MMMMMMMM") -> "rec_3   "
     */
    static const char *k0[3] = { "ZZZZ", "AAAA", "MMMM" };
    static const char *k1[3] = { "AAAAAAAA", "ZZZZZZZZ", "MMMMMMMM" };
    static const char *dt[3] = { "rec_1   ", "rec_2   ", "rec_3   " };

    unlink(FILE_MKEY);
    ASSERT_EQ(kopen(UNIT_MKEY, FILE_MKEY, KF_CREAT, &keys, kl, &rlen), K_OK);
    opened = 1;

    for (i = 0; i < 3; i++) {
        memcpy(k,     k0[i], MK_KL0);
        memcpy(k + 4, k1[i], MK_KL1);
        memcpy(d,     dt[i], MK_RLEN);
        ASSERT_EQ(kinsert(UNIT_MKEY, k, d), K_OK);
    }

    /* Scan by key0: AAAA, MMMM, ZZZZ */
    static const char *ord0[3] = { "AAAA", "MMMM", "ZZZZ" };
    memset(k, 0x00, sizeof k);
    for (i = 0; i < 3; i++) {
        ASSERT_EQ(knext(UNIT_MKEY, 0, k, d), K_OK);
        ASSERT(memcmp(k, ord0[i], MK_KL0) == 0);
    }
    ASSERT_EQ(knext(UNIT_MKEY, 0, k, d), K_NSR);

    /* Scan by key1: AAAAAAAA, MMMMMMMM, ZZZZZZZZ */
    static const char *ord1[3] = { "AAAAAAAA", "MMMMMMMM", "ZZZZZZZZ" };
    memset(k, 0x00, sizeof k);
    for (i = 0; i < 3; i++) {
        ASSERT_EQ(knext(UNIT_MKEY, 1, k, d), K_OK);
        ASSERT(memcmp(k + 4, ord1[i], MK_KL1) == 0);
    }
    ASSERT_EQ(knext(UNIT_MKEY, 1, k, d), K_NSR);

    ok = 1;
cleanup:
    if (opened) kclose(UNIT_MKEY);
    unlink(FILE_MKEY);
    return !ok;
}

/* ------------------------------------------------------------------ */
/* Stress: bulk insert, scan integrity, partial delete                */
/* ------------------------------------------------------------------ */

#define N_BULK 300

static int test_bulk_insert_scan_delete(void)
{
    int     ok = 0, opened = 0, i, count;
    int32_t keys = 1, keylen = 8, rlen = 8;
    char    k[9], d[9], prev_k[8];  /* 9 bytes so snprintf("%08d") fits with NUL */

    unlink(FILE_BULK);
    ASSERT_EQ(kopen(UNIT_BULK, FILE_BULK, KF_CREAT, &keys, &keylen, &rlen), K_OK);
    opened = 1;

    /* Insert N_BULK records with zero-padded decimal keys. */
    for (i = 0; i < N_BULK; i++) {
        snprintf(k, sizeof k, "%08d", i);
        snprintf(d, sizeof d, "%08d", i);
        ASSERT_EQ(kinsert(UNIT_BULK, k, d), K_OK);
    }

    /* Forward scan: strictly ascending, count == N_BULK. */
    memset(k, 0x00, sizeof k);
    memset(prev_k, 0x00, sizeof prev_k);
    count = 0;
    while (knext(UNIT_BULK, 0, k, d) == K_OK) {
        ASSERT(memcmp(k, prev_k, 8) > 0);
        memcpy(prev_k, k, 8);
        count++;
    }
    ASSERT_EQ(count, N_BULK);

    /* Delete every even-indexed record. */
    for (i = 0; i < N_BULK; i += 2) {
        snprintf(k, sizeof k, "%08d", i);
        ASSERT_EQ(kdelete(UNIT_BULK, 0, k), K_OK);
    }

    /* Scan again: N_BULK/2 records, all odd indices, strictly ascending. */
    memset(k, 0x00, sizeof k);
    memset(prev_k, 0x00, sizeof prev_k);
    count = 0;
    while (knext(UNIT_BULK, 0, k, d) == K_OK) {
        ASSERT(memcmp(k, prev_k, 8) > 0);
        memcpy(prev_k, k, 8);
        count++;
    }
    ASSERT_EQ(count, N_BULK / 2);

    /* Re-insert the deleted records. */
    for (i = 0; i < N_BULK; i += 2) {
        snprintf(k, sizeof k, "%08d", i);
        snprintf(d, sizeof d, "%08d", i);
        ASSERT_EQ(kinsert(UNIT_BULK, k, d), K_OK);
    }

    /* Final scan: all N_BULK records again, strictly ascending. */
    memset(k, 0x00, sizeof k);
    memset(prev_k, 0x00, sizeof prev_k);
    count = 0;
    while (knext(UNIT_BULK, 0, k, d) == K_OK) {
        ASSERT(memcmp(k, prev_k, 8) > 0);
        memcpy(prev_k, k, 8);
        count++;
    }
    ASSERT_EQ(count, N_BULK);

    ok = 1;
cleanup:
    if (opened) kclose(UNIT_BULK);
    unlink(FILE_BULK);
    return !ok;
}

static int test_reverse_insert_order(void)
{
    int     ok = 0, opened = 0, i, count;
    int32_t keys = 1, keylen = 8, rlen = 8;
    char    k[9], d[9], prev_k[8];  /* 9 bytes so snprintf("%08d") fits with NUL */

    unlink(FILE_BULK);
    ASSERT_EQ(kopen(UNIT_BULK, FILE_BULK, KF_CREAT, &keys, &keylen, &rlen), K_OK);
    opened = 1;

    /* Insert in reverse order to stress left-biased B-tree splits. */
    for (i = N_BULK - 1; i >= 0; i--) {
        snprintf(k, sizeof k, "%08d", i);
        memset(d, 0, sizeof d);
        ASSERT_EQ(kinsert(UNIT_BULK, k, d), K_OK);
    }

    /* Scan must still be sorted ascending. */
    memset(k, 0x00, sizeof k);
    memset(prev_k, 0x00, sizeof prev_k);
    count = 0;
    while (knext(UNIT_BULK, 0, k, d) == K_OK) {
        ASSERT(memcmp(k, prev_k, 8) > 0);
        memcpy(prev_k, k, 8);
        count++;
    }
    ASSERT_EQ(count, N_BULK);

    ok = 1;
cleanup:
    if (opened) kclose(UNIT_BULK);
    unlink(FILE_BULK);
    return !ok;
}

/* ------------------------------------------------------------------ */
/* Main                                                                 */
/* ------------------------------------------------------------------ */

int main(void)
{
    fprintf(stderr, "kopen / kclose:\n");
    RUN(test_open_create);
    RUN(test_open_unit_in_use);
    RUN(test_open_no_such_file);
    RUN(test_open_reopen_roundtrip);
    RUN(test_open_invalid_too_many_keys);
    RUN(test_open_invalid_zero_keylen);
    RUN(test_open_invalid_zero_rlen);

    fprintf(stderr, "\nkinsert / kread / kwrite:\n");
    RUN(test_insert_and_read);
    RUN(test_insert_duplicate_returns_k_re);
    RUN(test_read_missing_returns_k_nsr);
    RUN(test_kwrite_updates_data);

    fprintf(stderr, "\nknext / kprev:\n");
    RUN(test_knext_returns_sorted_order);
    RUN(test_kprev_returns_reverse_sorted_order);

    fprintf(stderr, "\nkdelete:\n");
    RUN(test_delete_middle_record);
    RUN(test_delete_missing_returns_k_nsr);
    RUN(test_delete_all_records);

    fprintf(stderr, "\nmulti-key:\n");
    RUN(test_multi_key_independent_indexes);

    fprintf(stderr, "\nstress:\n");
    RUN(test_bulk_insert_scan_delete);
    RUN(test_reverse_insert_order);

    fprintf(stderr, "\n%d / %d tests passed\n",
            _n_run - _n_fail, _n_run);
    return (_n_fail > 0) ? 1 : 0;
}
