/*
 * solver.c - Cache Lab Bonus: reverse-engineer a cache.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

/*
 * conflict - 清空后依次读入 n 个块（地址为 k << shift），再按原顺序读一遍。
 *     第二遍出现缺失返回 1（有块被换出），全部命中返回 0。
 */
static int conflict(int n, int shift)
{
    int k;

    cache_flush();
    for (k = 0; k < n; k++)
        cache_load((uint32_t)k << shift);
    for (k = 0; k < n; k++)
        if (!cache_load((uint32_t)k << shift))
            return 1;
    return 0;
}

void solve(void)
{
    int b = 0, s, E, wa, policy;
    int t, k, fifo_like = 0, lru_like = 0, other = 0;

    /* 1. b：读入块 0，第一个缺失的 2 的幂偏移就是块大小 */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    /* 2. E：b + s <= 16，所以地址 k << 16 一定都落在第 0 组。
          第一次放不下的块数减 1 就是 E。 */
    for (E = 1; E < 16; E++)
        if (conflict(E + 1, 16))
            break;

    /* 3. s：间隔 2^(b+t) 的 E+1 个块，t >= s 时全在同一组必然冲突，
          t < s 时每组最多 E 个不会冲突。第一个冲突的 t 就是 s。 */
    for (s = 0; s < 9; s++)
        if (conflict(E + 1, b + s))
            break;

    /* 4. 写分配：清空后写一次再读一次，读命中说明写缺失调入了块 */
    cache_flush();
    cache_store(0);
    wa = cache_load(0);

    /* 5. 替换策略：填满第 0 组，命中块 0，再调入一个新块。
          FIFO 换出块 0，LRU 换出块 1，RANDOM 多次试验结果不一致。 */
    policy = POLICY_LRU;
    if (E > 1) {
        for (t = 0; t < 64; t++) {
            cache_flush();
            for (k = 0; k < E; k++)
                cache_load((uint32_t)k << 16);
            cache_load(0);
            cache_load((uint32_t)E << 16);
            if (!cache_load(0))
                fifo_like++;
            else if (!cache_load((uint32_t)1 << 16))
                lru_like++;
            else
                other++;
        }
        if (fifo_like == 64)
            policy = POLICY_FIFO;
        else if (lru_like == 64)
            policy = POLICY_LRU;
        else
            policy = POLICY_RANDOM;
    }

    report(b, s, E, policy, wa);
}
