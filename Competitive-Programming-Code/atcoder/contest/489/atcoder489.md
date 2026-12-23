# AtCoder Beginner Contest 489

[AtCoder Beginner Contest 489 题目列表](https://atcoder.jp/contests/abc489/tasks)

### **A - Advent Calendar** ([原题](https://atcoder.jp/contests/abc489/tasks/abc489_a))

**题意**

高桥的圣诞倒数日历上有 $24$ 扇门，分别对应 $12$ 月 $1$ 日到 $24$ 日。每天早上他都会打开当天的门，问 $12$ 月 $D$ 日晚上还有多少扇门没开。

**思路**

当天早上已经开过门了，所以到晚上一共打开了 $D$ 扇，剩下 $24-D$ 扇。

时间复杂度和额外空间复杂度均为 `O(1)`。

```c++
#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define endl '\n'
#define pii pair<int, int>
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int d;
    cin >> d;
    cout << 24 - d << endl;
    return 0;
}
```

### **B - Matchups** ([原题](https://atcoder.jp/contests/abc489/tasks/abc489_b))

**题意**

$N$ 名选手一共进行了 $M$ 场比赛，第 $i$ 场由 $A_i$ 和 $B_i$ 对战。问有多少对不同的选手交过手。

**思路**

同一对选手可能交手多次，而且输入的顺序也可能不同。例如 $(2,5)$ 和 $(5,2)$ 应该只算一对。

每次把编号较小的放在前面，较大的放在后面，用这个二元组作为 `map` 的键。最后只关心出现过多少种键，输出 `cnt.size()` 即可。

时间复杂度为 `O(M log M)`，额外空间复杂度为 `O(M)`。

```c++
#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define endl '\n'
#define pii pair<int, int>
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;
    map<pii, int> cnt;
    for (int i = 1; i <= m; i++)
    {
        int a, b;
        cin >> a >> b;
        cnt[{min(a, b), max(a, b)}]++;
    }
    cout << cnt.size() << endl;

    return 0;
}
```

### **C - Meeting Room Reservation** ([原题](https://atcoder.jp/contests/abc489/tasks/abc489_c))

**题意**

有 $N$ 间会议室，第 $i$ 间已经被预约了 $[L_i,R_i)$ 这段时间。对于每次询问 $[S_j,E_j)$，求有多少间会议室在整段时间内都空闲。询问不会产生新的预约。

**思路**

把当前询问记为 $[L,R)$。如果每次都枚举所有会议室，时间复杂度为 `O(NQ)`，而 $N,Q$ 都能达到 $2\times 10^5$。

我们反过来数有多少间会议室和询问冲突。先找出所有在 $R$ 之前开始的预约，再去掉其中在 $L$ 时刻或之前就已结束的预约。

$$
\text{冲突数}=\#\{i:L_i<R\}-\#\{i:R_i\le L\}.
$$

为什么可以直接减？因为只要 $R_i\le L$，就一定有 $L_i<R_i\le L<R$，所以第二部分一定包含在第一部分里。这样就可以把左右端点拆开排序，每次做两次二分。

- `lower_bound(l.begin(), l.end(), R)` 找到第一个 $\ge R$ 的位置，前面有 $e$ 个左端点 $<R$。
- `upper_bound(r.begin(), r.end(), L)` 找到第一个 $>L$ 的位置，前面有 $b$ 个右端点 $\le L$。

答案就是 $N-(e-b)$。注意区间左闭右开，例如询问 $[3,5)$ 时，预约 $[1,3)$ 和 $[5,7)$ 都不会产生冲突。

时间复杂度为 `O((N+Q) log N)`，额外空间复杂度为 `O(N)`。

```c++
#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define endl '\n'
#define pii pair<int, int>
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, q;
    cin >> n >> q;

    vector<int> l, r;
    for (int i = 0; i < n; i++)
    {
        int a, b;
        cin >> a >> b;
        l.push_back(a);
        r.push_back(b);
    }
    sort(l.begin(), l.end());
    sort(r.begin(), r.end());

    for (int i = 1; i <= q; i++)
    {
        int L, R;
        cin >> L >> R;
        int num = 0;
        int e = lower_bound(l.begin(), l.end(), R) - l.begin();
        int b = upper_bound(r.begin(), r.end(), L) - r.begin();

        cout << n - (e - b) << endl;
    }

    return 0;
}
```

### **D - Christmas Wish Exchange** ([原题](https://atcoder.jp/contests/abc489/tasks/abc489_d))

**题意**

$N$ 个人参加礼物交换，第 $i$ 个人带来了礼物 $i$，想要礼物 $A_i$。每个人只能拿自己的礼物或自己想要的礼物，每件礼物恰好分给一个人。求最多能有多少人拿到想要的礼物。

**思路**

#### 1. 哪些人可以交换礼物？

从 $i$ 向 $A_i$ 连一条有向边，每个点恰好有一条出边。

假设 $i$ 拿走了 $A_i$ 的礼物，那么 $A_i$ 就不能再拿自己的礼物，只能继续拿 $A_{A_i}$ 的礼物。沿着这条链走下去，最终一定会遇到重复的点。

如果第一次重复的点不是起点，那么它的礼物就同时被链上的前驱和环上的前驱拿走了，产生矛盾。因此交换必须回到起点，形成一个环。

反过来，每个环上的人都拿走下一个人的礼物，环外的人保留自己的礼物，就能让所有环上的人同时满足愿望。答案就是所有环上的点数之和。

#### 2. 拓扑排序删掉环外的点

用 `d[i]` 表示当前还有多少人想要礼物 $i$。如果入度为 $0$，没人能接手这件礼物，$i$ 只能自己留下它，于是可以删掉 $i$，并将 `d[a[i]]` 减一。

把所有入度为 $0$ 的点放进队列，重复上述操作。环上的点始终有环内前驱，不会被删掉。队列为空时，剩下的点入度至少为 $1$，出度恰好为 $1$，由入度之和等于出度之和可知，每个点的入度也恰好为 $1$，因此只剩下若干个环。

例如样例一中，$5\to4\to3$ 连到环 $1\to2\to3\to1$ 上。依次删掉 $5,4$ 后，$3$ 还有前驱 $2$，所以答案是 $5-2=3$。

代码中的 `ans` 统计的是删掉的点数，最后输出 `n - ans`。

时间复杂度和额外空间复杂度均为 `O(N)`。

```c++
#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define endl '\n'
#define pii pair<int, int>
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;

    vector<int> a(n + 1), d(n + 1, 0);

    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
        d[a[i]]++;
    }

    queue<int> q;
    for (int i = 1; i <= n; i++)
        if (d[i] == 0)
            q.push(i);

    int ans = 0;
    while (q.size())
    {
        ans++;
        auto x = q.front();
        q.pop();
        d[a[x]]--;
        if (!d[a[x]])
            q.push(a[x]);
    }
    cout << n - ans << endl;
    return 0;
}
```

### **E - Two Santas** ([原题](https://atcoder.jp/contests/abc489/tasks/abc489_e))

**题意**

$M$ 栋房子围成一圈，编号从 $1$ 到 $M$。有 $N$ 个送礼方案，第 $i$ 个方案从 $S_i$ 开始，沿编号递增的方向连续给 $L_i$ 栋房子送礼，走过 $M$ 后回到 $1$。

两位圣诞老人各选一个方案，要让每栋房子至少收到一份礼物。两人没有区别，求有多少种选法。

**思路**

#### 1. 把环上的覆盖转化成区间包含

枚举两个方案需要 `O(N²)`，而 $N$ 最大为 $2\times10^5$。先固定一个方案，看看另一个方案需要满足什么条件。

从 $s$ 开始把环展开一圈，得到闭区间 $[s,s+M-1]$。对于长度为 $l$ 的方案，分成两段。

- 已经发过礼物的部分为 $a=[s,s+l-1]$。
- 还需要发礼物的部分为 $b=[s+l,s+M-1]$。

例如 $M=10$，方案 $(8,9)$ 覆盖 $[8,16]$，对应房子 $8,9,10,1,2,3,4,5,6$，只漏了 $7$。展开后这栋房子的位置是 $17$，所以 $b=[17,17]$。

#### 2. 为什么不用复制区间，也不用除以 2？

两个方案起点相同时，都会漏掉起点前一栋房子，因为 $L_i<M$。因此只考虑 $S_i<S_j$ 的情况。

方案 $i$ 漏掉的最后一栋房子是 $S_i$ 的前一栋，展开后位于 $S_i+M-1$。方案 $j$ 从 $S_j$ 出发，必须至少走到这里，所以

$$
S_j+L_j-1\ge S_i+M-1.
$$

同时，如果 $S_j>S_i+L_i$，那么房子 $S_j-1$ 就落在两个方案之间的空隙里。方案 $j$ 绕一圈也到不了自己的前一栋，因此还必须有

$$
S_j\le S_i+L_i.
$$

这两个条件合起来恰好是 $a_j\supseteq b_i$。反过来，满足包含关系就补齐了所有漏掉的房子。

由于 $a_i$ 的右端点小于 $S_i+M-1$，更小于 $b_j$ 的右端点 $S_j+M-1$，反过来的 $a_i\supseteq b_j$ 一定不成立。这样每对合法方案恰好统计一次。

#### 3. 排序处理左端点，树状数组统计右端点

把 `a` 和 `b` 分别按左端点从小到大排序。枚举当前的 $b=[bl,br]$，要求统计满足下面两个条件的 $a=[al,ar]$。

$$
al\le bl,\qquad ar\ge br.
$$

随着 $bl$ 增大，满足第一个条件的区间只会越来越多。用指针 `j` 扫描 `a`，每次把所有新满足 $al\le bl$ 的区间加入树状数组。

可以先把树状数组想成一个普通的频次数组 `cnt`。执行 `add(a[j].second, 1)` 就相当于 `cnt[ar]++`，表示右端点在 $ar$ 的候选区间又多了一个。

此时 `sum(x)` 表示右端点 $\le x$ 的候选区间个数。我们要保留 $ar=br$ 的情况，所以减去右端点 $\le br-1$ 的个数即可。

$$
\text{本次贡献}=\operatorname{sum}(2M)-\operatorname{sum}(br-1).
$$

#### 4. 用样例一检查边界

$M=10$ 时，方案 $(1,5)$ 漏掉 $[6,10]$，方案 $(6,5)$ 恰好覆盖 $[6,10]$。这里左右端点都取到了等号，因此加入时要用 `<= bl`，查询时要减去 `sum(br - 1)`。

样例中另外两对是 $(6,5)$ 与 $(8,9)$、$(3,5)$ 与 $(8,9)$，一共 $3$ 对。

所有端点都不超过 $2M-1$，所以更新上限和查询总数的位置统一取 $2M$。例如 $M=6$ 时，若只更新到 $12$，却调用 `sum(18)`，查询会访问 `tr[18]` 和 `tr[16]`。这两个位置都没有被更新，连已经加入的区间也会漏掉。

答案最多为 $\binom N2$，需要用 `long long`。排序和树状数组操作的总时间复杂度为 `O(N log N + N log M)`，额外空间复杂度为 `O(N+M)`。

```c++
#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define endl '\n'
#define pii pair<int, int>

const int N = 1e6 + 10;
int tr[N], n, m;
int lowbit(int x)
{
    return x & (-x);
}
void add(int x, int k)
{
    for (int i = x; i <= 2 * m; i += (lowbit(i)))
        tr[i] += k;
}
ll sum(int x)
{
    ll ans = 0;
    for (int i = x; i; i -= (lowbit(i)))
        ans += tr[i];
    return ans;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n >> m;
    vector<pii> a, b;
    // a 区间是我们已经发过礼物的
    // b 区间是我们还需要发礼物的
    for (int i = 1; i <= n; i++)
    {
        int s, l;
        cin >> s >> l;
        a.push_back({s, s + l - 1});
        b.push_back({s + l, s + m - 1});
    }

    sort(a.begin(), a.end());
    sort(b.begin(), b.end());

    ll ans = 0, j = 0;

    for (auto &[bl, br] : b)
    {
        while (j < n && a[j].first <= bl)
        {
            add(a[j].second, 1);
            j++;
        }
        ans += (sum(m * 2) - sum(br - 1));
    }

    cout << ans << endl;
    return 0;
}
```
