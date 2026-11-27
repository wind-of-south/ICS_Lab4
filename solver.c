/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

void solve(void)
{
    int b = 0;

    /* Load block 0. The first power-of-two offset that misses is its size. */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    int E = 0,evicted = 0;
    const int times = 256;
    for(int n=1;n<=16;n++){
        for(int trial = 0;trial<times && !evicted;trial++){
            cache_flush();
            cache_load(0);
            for(uint32_t tag=1;tag<=n;tag++){
                cache_load(tag << (b+9));
            }
            if(cache_load(0) == 0) evicted = 1;
        }
        if(evicted){
            E = n;
            break;
        }
    }

    int s = 0, found = 0;
    for (int i = 0; i <= 9; i++) {
        for (int trial = 0; trial < times && !found; trial++) {
            cache_flush();
            cache_load(0);                 
            for (uint32_t tag = 1; tag <= (uint32_t)E; tag++)
                cache_load(tag << (b + i));         
            if (cache_load(0) == 0) found = 1;
        }
        if (found){
            s = i;
            break;
        }
    }

    cache_flush();
    cache_store(0);
    int w = cache_load(0);

    int policy = POLICY_LRU;
    if (E > 1) {
        int hits = 0;
        for (int trial = 0; trial < times; trial++) {
            cache_flush();
            for (uint32_t t = 0; t < (uint32_t)E; t++)
                cache_load(t << (b + s));    
            cache_load(0);                    
            cache_load((uint32_t)E << (b + s)); 
            if (cache_load(0)) hits++;        
        }
        if (hits == times)      policy = POLICY_LRU;
        else if (hits == 0)     policy = POLICY_FIFO;
        else                    policy = POLICY_RANDOM;
    }

    /* TODO: Find s, E, policy and write_allocate, then report them here. */
    report(b, s, E, policy, w);
}
