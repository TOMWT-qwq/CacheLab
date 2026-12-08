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

    int e=1;
    cache_flush();
    for(char ok=0;;++e)
    {
        for(int i=0;i<=e;cache_load((unsigned)(i++)<<20));
        for(int i=0;i<=e;++i)if(!cache_load((unsigned)(i)<<20)){ok=1;break;}
        if(ok)break;
    }

    int s=1;
    cache_flush();
    for(char ok=0;;++s)
    {
        for(int j=1;j<=e;++j)cache_load(j<<20);
        for(int i=0;i<=s;++i)
            for(int j=1;j<=e;++j)cache_load(j<<20|1u<<(b+i));
        for(int j=1;j<=e;++j)if(!cache_load(j<<20)){ok=1;break;}
        for(int i=0;i<=s&&!ok;++i)
            for(int j=1;j<=e;++j)if(!cache_load(j<<20|1u<<(b+i))){ok=1;break;}
        if(ok)break;
    }

    int write_allocate=0;
    cache_flush();
    cache_store(0);
    if(cache_store(0))write_allocate=1;

    int policy=POLICY_RANDOM,cnt=0;
    cache_flush();
    for(int j=1;j<=e;++j)cache_load(j<<20);
    cache_load(1<<20);
    cache_load(0);
    if(!cache_load(1<<20))policy=POLICY_FIFO,++cnt;
    else if(!cache_load(2<<20))policy=POLICY_LRU,++cnt;
    cache_flush();
    for(int j=1;j<=e;++j)cache_load(j<<20);
    cache_load(1<<20);
    cache_load(0);
    if(!cache_load(1<<20)&&policy==POLICY_FIFO)++cnt;
    else if(!cache_load(2<<20)&&policy==POLICY_LRU)++cnt;
    for(int j=1;j<=e;++j)cache_load(j<<20);
    cache_load(1<<20);
    cache_load(0);
    if(!cache_load(1<<20)&&policy==POLICY_FIFO)++cnt;
    else if(!cache_load(2<<20)&&policy==POLICY_LRU)++cnt;
    for(int j=1;j<=e;++j)cache_load(j<<20);
    cache_load(1<<20);
    cache_load(0);
    if(!cache_load(1<<20)&&policy==POLICY_FIFO)++cnt;
    else if(!cache_load(2<<20)&&policy==POLICY_LRU)++cnt;
    if(cnt<4)policy=POLICY_RANDOM;
    report(b, s, e, policy, write_allocate);
}
