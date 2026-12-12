/*
 * test_hash_table.c - test driver for hash_table.c / hash_table.h
 *
 * build: gcc -std=c11 -Wall -Wextra hash_table.c test_hash_table.c -o test_hash_table
 * run:   ./test_hash_table        (returns 0 if every check passes)
 *
 * Notes:
 *   - The header does not export DELETED, so the open-addressing checks
 *     declare it themselves.
 *   - The library prints "Key not found!" to stdout on a failed delete, so
 *     those cases are labelled "[expected]" in the output.
 *   - There is no lookup or destroy function in the API, so this file
 *     implements find_* and free_* locally.
 */

#include <stdio.h>
#include <stdlib.h>
#include "hash_table.h"

extern item *DELETED;   /* defined in hash_table.c, not in hash_table.h */

static int checks = 0;
static int failures = 0;

#define CHECK(cond)                                                          \
    do {                                                                     \
        checks++;                                                            \
        if (cond) {                                                          \
            printf("  pass  %s\n", #cond);                                   \
        } else {                                                             \
            failures++;                                                      \
            printf("  FAIL  %s  (line %d)\n", #cond, __LINE__);              \
        }                                                                    \
    } while (0)

#define CHECK_EQ(got, want)                                                  \
    do {                                                                     \
        long g_ = (long)(got), w_ = (long)(want);                            \
        checks++;                                                            \
        if (g_ == w_) {                                                      \
            printf("  pass  %s == %ld\n", #got, g_);                         \
        } else {                                                             \
            failures++;                                                      \
            printf("  FAIL  %s == %s  (got %ld, want %ld, line %d)\n",       \
                   #got, #want, g_, w_, __LINE__);                           \
        }                                                                    \
    } while (0)

/* ---------- helpers: the API has no lookup or teardown ---------- */

static int count_sc(table *t) {
    int n = 0;
    for (int i = 0; i < t->capacity; i++)
        for (item *p = t->arr[i]; p; p = p->next) n++;
    return n;
}

static int count_oa(table *t) {
    int n = 0;
    for (int i = 0; i < t->capacity; i++)
        if (t->arr[i] != NULL && t->arr[i] != DELETED) n++;
    return n;
}

static int find_sc(table *t, int key, int *val) {
    for (item *p = t->arr[hash_func1(key, t->capacity)]; p; p = p->next)
        if (p->key == key) { if (val) *val = p->val; return 1; }
    return 0;
}

static int find_oa(table *t, int key, int *val) {
    int pos = hash_func1(key, t->capacity);
    int i = 1;
    /* bounded so a bad probe sequence cannot hang the test */
    for (int probes = 0; probes < t->capacity; probes++) {
        item *p = t->arr[pos];
        if (p == NULL) return 0;
        if (p != DELETED && p->key == key) { if (val) *val = p->val; return 1; }
        pos = (pos + (i++) * hash_func2(key, t->capacity)) % t->capacity;
    }
    return 0;
}

static void free_sc(table *t) {
    for (int i = 0; i < t->capacity; i++) {
        item *p = t->arr[i];
        while (p) { item *next = p->next; free(p); p = next; }
    }
    free(t->arr);
    free(t);
}

static void free_oa(table *t) {
    for (int i = 0; i < t->capacity; i++)
        if (t->arr[i] != NULL && t->arr[i] != DELETED) free(t->arr[i]);
    free(t->arr);
    free(t);
}

/* how many distinct slots probe(k) can visit: capacity / gcd(capacity, step) */
static int probe_coverage(int key, int capacity) {
    int a = capacity, b = hash_func2(key, capacity);
    while (b) { int r = a % b; a = b; b = r; }
    return capacity / a;
}

/* ---------- creation / load factor ---------- */

static void test_create_table_and_load_factor(void) {
    printf("\n== create_table / load_factor ==\n");
    table *t = create_table(4);

    CHECK_EQ(t->size, 0);
    CHECK_EQ(t->capacity, 4);
    CHECK(t->arr[0] == NULL && t->arr[1] == NULL &&
          t->arr[2] == NULL && t->arr[3] == NULL);
    CHECK(load_factor(t) == 0.0);

    t->size = 3;
    double lf = load_factor(t);          /* must be real division now */
    CHECK(lf > 0.7499 && lf < 0.7501);

    free(t->arr);
    free(t);
}

/* ---------- separate chaining ---------- */

static void test_sc_insert(void) {
    printf("\n== separate chaining: insert / size ==\n");
    table *t = create_table(4);

    insert_sc(&t, 1, 10);
    CHECK_EQ(t->size, 1);          /* empty-bucket insert must count */
    CHECK_EQ(count_sc(t), 1);

    insert_sc(&t, 5, 50);          /* 5 % 4 == 1: same bucket */
    CHECK_EQ(t->size, 2);
    CHECK_EQ(count_sc(t), 2);

    int v = 0;
    CHECK(find_sc(t, 1, &v) && v == 10);
    CHECK(find_sc(t, 5, &v) && v == 50);
    CHECK(!find_sc(t, 2, NULL));

    free_sc(t);
}

static void test_sc_delete(void) {
    printf("\n== separate chaining: delete ==\n");
    table *t = create_table(8);

    insert_sc(&t, 1, 10);
    insert_sc(&t, 9, 90);
    insert_sc(&t, 17, 170);        /* bucket 1 chain: 17 -> 9 -> 1 */
    CHECK_EQ(t->size, 3);

    delete_sc(t, 9);               /* middle */
    CHECK_EQ(t->size, 2);
    CHECK_EQ(count_sc(t), 2);
    CHECK(find_sc(t, 1, NULL));
    CHECK(find_sc(t, 17, NULL));
    CHECK(!find_sc(t, 9, NULL));

    delete_sc(t, 17);              /* head */
    CHECK_EQ(t->size, 1);
    CHECK(find_sc(t, 1, NULL));

    delete_sc(t, 1);               /* tail */
    CHECK_EQ(t->size, 0);
    CHECK(t->arr[1] == NULL);
    CHECK_EQ(count_sc(t), 0);

    insert_sc(&t, 2, 20);          /* bucket 2 */
    delete_sc(t, 2);
    CHECK_EQ(t->size, 0);
    CHECK(t->arr[2] == NULL);

    printf("  [expected] ");
    fflush(stdout);
    delete_sc(t, 12345);           /* library prints "Key not found!" */
    CHECK_EQ(t->size, 0);

    free_sc(t);
}

static void test_sc_rehash(void) {
    printf("\n== separate chaining: rehash at 0.75 ==\n");
    table *t = create_table(4);

    for (int k = 1; k <= 4; k++) insert_sc(&t, k, k * 10);
    CHECK_EQ(t->capacity, 4);
    CHECK_EQ(t->size, 4);

    insert_sc(&t, 5, 50);          /* 4/4 > 0.75 -> rehash, then insert */
    CHECK_EQ(t->capacity, 8);
    CHECK_EQ(t->size, 5);
    CHECK_EQ(count_sc(t), 5);
    for (int k = 1; k <= 5; k++) CHECK(find_sc(t, k, NULL));

    free_sc(t);
}

static void test_sc_stress(void) {
    printf("\n== separate chaining: 500-key stress ==\n");
    table *t = create_table(8);

    for (int k = 0; k < 500; k++) insert_sc(&t, k, k);
    CHECK_EQ(t->size, 500);
    CHECK_EQ(count_sc(t), 500);
    CHECK(t->capacity > 8);        /* it had to grow */

    for (int k = 0; k < 500; k += 2) delete_sc(t, k);
    CHECK_EQ(t->size, 250);
    CHECK_EQ(count_sc(t), 250);

    int ok = 1;
    for (int k = 1; k < 500; k += 2) if (!find_sc(t, k, NULL)) ok = 0;
    for (int k = 0; k < 500; k += 2) if (find_sc(t, k, NULL)) ok = 0;
    CHECK(ok);

    free_sc(t);
}

/* ---------- open addressing ---------- */

static void test_oa_insert_and_tombstone(void) {
    printf("\n== open addressing: insert / delete / tombstone reuse ==\n");
    table *t = create_table(8);

    insert_oa(&t, 2, 20);
    CHECK_EQ(t->size, 1);
    CHECK(t->arr[2] != NULL && t->arr[2]->key == 2);

    delete_oa(t, 2);
    CHECK_EQ(t->size, 0);
    CHECK(t->arr[2] == DELETED);

    insert_oa(&t, 10, 100);        /* 10 % 8 == 2: should reuse the tombstone */
    CHECK_EQ(t->size, 1);
    CHECK(t->arr[2] != NULL && t->arr[2]->key == 10);
    CHECK_EQ(count_oa(t), 1);

    int v = 0;
    CHECK(find_oa(t, 10, &v) && v == 100);

    free_oa(t);
}

static void test_oa_probe_past_tombstone(void) {
    printf("\n== open addressing: probing across a tombstone ==\n");
    table *t = create_table(8);

    insert_oa(&t, 1, 10);          /* home 1 */
    insert_oa(&t, 5, 50);          /* home 5 */
    insert_oa(&t, 9, 90);          /* home 1 -> step 3 -> slot 4 */
    CHECK_EQ(t->size, 3);
    CHECK_EQ(count_oa(t), 3);

    int v = 0;
    CHECK(find_oa(t, 9, &v) && v == 90);

    delete_oa(t, 1);               /* leaves a tombstone at slot 1 */
    CHECK_EQ(t->size, 2);
    CHECK(t->arr[1] == DELETED);

    /* key 9 lives past the tombstone: the search must keep probing */
    CHECK(find_oa(t, 9, &v) && v == 90);
    CHECK(!find_oa(t, 1, NULL));

    /* a new key whose home is slot 1 reuses the tombstone */
    insert_oa(&t, 17, 170);
    CHECK_EQ(t->size, 3);
    CHECK(t->arr[1] != NULL && t->arr[1]->key == 17);
    CHECK(find_oa(t, 9, &v) && v == 90);   /* still reachable */

    free_oa(t);
}

static void test_oa_rehash(void) {
    printf("\n== open addressing: rehash above 0.75 ==\n");
    table *t = create_table(8);

    for (int k = 0; k < 7; k++) insert_oa(&t, k, k * 10);
    CHECK_EQ(t->capacity, 8);
    CHECK_EQ(t->size, 7);

    insert_oa(&t, 7, 70);          /* 7/8 = 0.875 > 0.75 -> rehash to 16 */
    CHECK_EQ(t->capacity, 16);
    CHECK_EQ(t->size, 8);
    CHECK_EQ(count_oa(t), 8);
    for (int k = 0; k < 8; k++) CHECK(find_oa(t, k, NULL));

    free_oa(t);
}

static void test_oa_missing(void) {
    printf("\n== open addressing: delete a missing key ==\n");
    table *t = create_table(8);
    printf("  [expected] ");
    fflush(stdout);
    delete_oa(t, 5);               /* empty slot -> immediate "not found" */
    CHECK_EQ(t->size, 0);
    CHECK(t->arr[5] == NULL);
    free_oa(t);
}

/* ---------- informational: probe step quality ---------- */

static void probe_quality(void) {
    printf("\n== probe step coverage (informational) ==\n");
    int cap = 8, bad = 0;

    for (int k = 0; k < 8; k++) {
        int cov = probe_coverage(k, cap);
        if (cov < cap) {
            bad++;
            printf("  WARN  key=%d step=%d reaches only %d/%d slots\n",
                   k, hash_func2(k, cap), cov, cap);
        }
    }
    if (!bad) printf("  every probe sequence covers the table\n");
    else printf("  even step + power-of-two capacity cannot reach every slot;\n"
                "  a colliding insert can then spin even though slots are free\n");
}

int main(void) {
    printf("hash table test suite\n");

    test_create_table_and_load_factor();
    test_sc_insert();
    test_sc_delete();
    test_sc_rehash();
    test_sc_stress();
    test_oa_insert_and_tombstone();
    test_oa_probe_past_tombstone();
    test_oa_rehash();
    test_oa_missing();

    probe_quality();

    printf("\n%d checks, %d failure(s)\n", checks, failures);
    return failures ? 1 : 0;
}
