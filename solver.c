/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"
void solve(void)
{
    int b = 0, s = 0, E = 0;
    int policy = POLICY_LRU;
    int write_allocate;
    int i, n, p, trial;
    int all_hit;
    int hit_count = 0;
    int miss_count = 0;
    uint32_t stride;
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;
    stride = 1u << (b + 9);
    for (n = 1; n <= 17; n++) {
        cache_flush();
        for (i = 0; i < n; i++)
            cache_load(i * stride);
        all_hit = 1;
        for (i = 0; i < n; i++) {
            if (!cache_load(i * stride)) {
                all_hit = 0;
                break;
            }
        }
        if (!all_hit) {
            E = n - 1;
            break;
        }
    }
    for (p = 1; p <= 9; p++) {
        stride = 1u << (b + p);
        cache_flush();
        for (i = 0; i <= E; i++)
            cache_load(i * stride);
        all_hit = 1;
        for (i = 0; i <= E; i++) {
            if (!cache_load(i * stride)) {
                all_hit = 0;
                break;
            }
        }
        if (!all_hit) {
            s = p;
            break;
        }
    }
    cache_flush();
    cache_store(0);
    write_allocate = cache_load(0);
    if (E > 1) {
        stride = 1u << (b + s);
        for (trial = 0; trial < 512; trial++) {
            cache_flush();
            for (i = 0; i < E; i++)
                cache_load(i * stride);
            cache_load(0);
            cache_load(E * stride);
            if (cache_load(0))
                hit_count++;
            else
                miss_count++;
            if (hit_count > 0 && miss_count > 0)
                break;
        }
        if (hit_count > 0 && miss_count > 0)
            policy = POLICY_RANDOM;
        else if (miss_count == 0)
            policy = POLICY_LRU;
        else
            policy = POLICY_FIFO;
    }
    report(b, s, E, policy, write_allocate);
}