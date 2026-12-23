# AtCoder Beginner Contest 488

[AtCoder Beginner Contest 488 题目列表](https://atcoder.jp/contests/abc488/tasks)

### **A - AB** ([原题](https://atcoder.jp/contests/abc488/tasks/abc488_a))

**题意**

给定三个长度均为 $2$ 的大写字母串 $S,T,U$。从 $S$ 和 $T$ 中各选一个字符，按这个顺序拼接，判断能否得到 $U$。可以则输出 `Yes`，否则输出 `No`。

**思路**

因为拼接顺序固定，所以只需要判断 `u[0]` 是否在 $S$ 中出现，`u[1]` 是否在 $T$ 中出现。用 `find` 查找，返回值为 `string::npos` 表示没有找到。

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

    string s, t, u;
    cin >> s >> t >> u;

    if (s.find(u[0]) != string::npos && t.find(u[1]) != string::npos )
        cout << "Yes" << endl;
    else
        cout << "No" << endl;

    return 0;
}
```

### **B - Abstract** ([原题](https://atcoder.jp/contests/abc488/tasks/abc488_b))

**题意**

给定一个只包含小写英文字母的字符串 $S$，将其中出现过的每种字符恰好输出一次，顺序任意。

**思路**

直接用 `set<char>` 去重，遍历集合就可以按字母顺序输出。例如 `programming` 去重后可以输出 `agimnopr`。

集合中最多有 $26$ 个字符，时间复杂度为 `O(|S|)`，额外空间复杂度为 `O(1)`。

```c++
#include <bits/stdc++.h>

using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    string str;
    set<char> ans;
    cin >> str;
    for (auto x : str)
        ans.emplace(x);
    for (auto x : ans)
        cout << x;

    return 0;
}
```

### **C - Swap to Gather 2** ([原题](https://atcoder.jp/contests/abc488/tasks/abc488_c))

**题意**

给定长度为 $N$ 的 $01$ 串 $S$，其中至少有一个 `1`。每次可以交换任意两个位置的字符，求使所有 `1` 连在一起的最少交换次数。

**思路**

假设一共有 $cnt$ 个 `1`，那么最后这些 `1` 一定占据一个长度为 $cnt$ 的连续区间。

如果这个区间里已经有 $res$ 个 `1`，那么区间内还剩 $cnt-res$ 个 `0`，区间外也恰好有 $cnt-res$ 个 `1`。每次交换最多填补一个空位，把区间内的 `0` 和区间外的 `1` 一一交换，刚好需要 $cnt-res$ 次。

所以只要找到包含 `1` 最多的长度为 $cnt$ 的区间即可。用 $pre[i]$ 表示前 $i$ 个字符中 `1` 的个数，枚举左端点 $i$，则

$$
res=pre[i+cnt-1]-pre[i-1].
$$

用 $ans$ 记录 $res$ 的最大值，答案就是 $cnt-ans$。

时间复杂度为 `O(N)`，额外空间复杂度为 `O(N)`。

```c++
#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, cnt = 0;
    string str;
    cin >> n >> str;
    str = " " + str;
    vector<int> pre(n + 1, 0);
    for (int i = 1; i <= n; i++)
    {
        if (str[i] == '1')
            pre[i] = 1, cnt++;
        pre[i] += pre[i - 1];
    }

    int ans = -1;
    for (int i = 1; i <= n - cnt + 1; i++)
    {
        int res = pre[i + cnt - 1] - pre[i - 1];
        ans = max(ans, res);
    }
    cout << cnt - ans << endl;

    return 0;
}
```

### **D - Moving Rooms** ([原题](https://atcoder.jp/contests/abc488/tasks/abc488_d))

**题意**

有 $N$ 个房间和 $N$ 个人，最开始第 $i$ 个人在房间 $i$。每次操作，所有人同时从当前房间 $i$ 移动到房间 $P_i$。求有多少对人 $(x,y)$（$1\le x<y\le N$）能在某次操作后出现在同一个房间。

**思路**

#### 1. 走到同一个环就能相遇吗？

从 $i$ 向 $P_i$ 连一条有向边。每个点只有一条出边，沿着出边一直走，最终一定会进入一个环。

以样例一为例，$1\to 4\to 1$ 构成一个环。人 $1$ 和人 $4$ 每次都会互换房间，无论走多少步都不会相遇。但人 $6$ 沿着 $6\to 3\to 4$ 走两步后，恰好能遇到绕了一圈回来的人 $4$。

在环上选一个点 $root$，设环长为 $L$，$d[i]$ 表示从 $i$ 第一次走到 $root$ 需要的步数。以后每绕一圈都会回到 $root$，所以到达 $root$ 的时刻为

$$
d[i],\ d[i]+L,\ d[i]+2L,\ldots
$$

两个人一旦相遇，后面就会一直走在一起，因此一定会同时到达 $root$。反过来，如果两人的距离模 $L$ 同余，先到的人多绕几圈就能等到另一个人。因此只需要统计 **根相同且距离对环长取模后相同** 的点对。

#### 2. 用带权并查集维护距离和环长

按编号依次加入边 $i\to x$，其中 $x=P_i$。处理到 $i$ 时，它的出边还没有加入，所以 $i$ 仍是所在集合的根。调用 `find(x)` 得到根 $y$，路径压缩后 $d[x]$ 就是从 $x$ 到 $y$ 的距离。

- 若 $i\ne y$，从 $i$ 先走一步到 $x$，再走 $d[x]$ 步到 $y$，因此令 `p[i] = y`，`d[i] = d[x] + 1`。
- 若 $i=y$，说明从 $x$ 出发又能走回 $i$，刚加入的边使路径闭合。记录 `len[i] = d[x] + 1`，保留 $i$ 作为根。

路径压缩时要先递归求出原父节点到根的距离，再执行 `d[x] += d[p[x]]`，最后才能修改 `p[x]`。

#### 3. 分组统计

样例一中，以 $4$ 为根的环长为 $2$。点 $1,3$ 到根的距离都是 $1$，点 $4,6$ 到根的距离分别为 $0,2$。因此得到两对 $(1,3)$ 和 $(4,6)$。

用 `map` 统计每个 $(root,d[i]\bmod len[root])$ 出现的次数。每组有 $b$ 个人，就贡献 $\frac{b(b-1)}2$ 对，答案用 `long long` 保存。

时间复杂度为 `O(N log N)`，额外空间复杂度为 `O(N)`。

```c++
#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define endl '\n'
#define pii pair<int, int>
const int N = 2e5 + 10;
int p[N], d[N], len[N];
int find(int x)
{
    if (p[x] != x)
    {
        int tmp = find(p[x]);
        d[x] += d[p[x]];
        p[x] = tmp;
    }
    return p[x];
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    for (int i = 0; i <= n; i++)
        p[i] = i;

    for (int i = 1; i <= n; i++)
    {
        int x;
        cin >> x;
        int y = find(x);
        if (i == y)
            len[i] = d[x] + 1;
        else
        {
            p[i] = y;
            d[i] = d[x] + 1;
        }
    }

    map<pii, int> cnt;
    ll ans = 0;
    for (int i = 1; i <= n; i++)
    {
        int x = find(i);
        cnt[{x, d[i] % len[x]}]++;
    }

    for (auto [a, b] : cnt)
        ans += (ll)b * ((ll)b - 1) / 2;

    cout << ans << endl;

    return 0;
}
```

### **E - High Average Segments** ([原题](https://atcoder.jp/contests/abc488/tasks/abc488_e))

**题意**

给定长度为 $N$ 的整数序列 $A$，求出所有非空连续子数组的平均值。将这 $\frac{N(N+1)}2$ 个平均值从小到大排序，记第 $K$ 小的值为 $X$，输出 $\lfloor X\rfloor$。

**思路**

#### 1. 二分答案

$N$ 最大为 $10^5$，直接枚举所有区间会超时。题目只要求第 $K$ 小的平均值的整数部分，所以可以在 $[\min A,\max A]$ 内二分整数 $mid$。

设 $cnt(mid)$ 表示平均值 **严格小于** $mid$ 的区间个数。

- 如果 $cnt(mid)<K$，说明第 $K$ 小的平均值至少为 $mid$，令 `l = mid`。
- 如果 $cnt(mid)\ge K$，说明第 $K$ 小的平均值小于 $mid$，令 `r = mid - 1`。

随着 $mid$ 增大，$cnt(mid)$ 单调不减。我们要找满足 $cnt(mid)<K$ 的最大整数，也就是 $\lfloor X\rfloor$。因为左端点会更新为 $mid$，所以取上中点，避免只剩两个数时陷入死循环。

#### 2. 平均值怎么转化成逆序对？

对于区间 $[l,r]$，有

$$
\frac{\sum_{i=l}^r A_i}{r-l+1}<mid
\iff \sum_{i=l}^r (A_i-mid)<0.
$$

令 $b_i=A_i-mid$，求出它的前缀和 $q$，其中 $q_0=0$。那么

$$
q_r-q_{l-1}<0\iff q_{l-1}>q_r.
$$

由于 $l-1<r$，这恰好是一个逆序对。每个逆序对也唯一对应一个满足条件的区间，所以 $cnt(mid)$ 就是 $q_0,q_1,\ldots,q_N$ 的逆序对个数。这里要把 $q_0$ 算进去，否则会漏掉所有从第一个位置开始的区间。

#### 3. 归并排序统计逆序对

左右两部分分别有序后，如果 $q_i>q_j$，那么左半部分从 $i$ 到 $mid$ 的数都大于 $q_j$，一次就可以累加 $mid-i+1$ 对。这里的 $mid$ 是归并区间的中点。

当 $q_i=q_j$ 时，对应区间的平均值刚好等于二分的值，不能计入答案，所以代码中用 `q[i] <= q[j]` 时优先取左边。

#### 4. 用样例检查二分边界

样例一中 $A=[1,2,3]$，$K=2$。

- 当 $mid=2$ 时，$b=[-1,0,1]$，$q=[0,-1,-1,0]$。第一个 $0$ 和后面两个 $-1$ 分别构成逆序对，所以 $cnt(2)=2$，说明 $X<2$。
- 当 $mid=1$ 时，$q=[0,0,1,3]$，没有逆序对，所以 $X\ge 1$。

因此 $1\le X<2$，答案为 $1$。

注意归并排序会改变 $q$ 的顺序。比如上面的 $[0,-1,-1,0]$ 排序后变成 $[-1,-1,0,0]$，此时 $q_0$ 已经变成了 $-1$。所以要给 $q$ 分配 $N+1$ 个位置，并在每次重新计算前缀和之前将 `q[0]` 置为 $0$。

设 $V=\max A-\min A+1$，每次判断需要一次归并排序。时间复杂度为 `O(N log N log V)`，额外空间复杂度为 `O(N)`。

```c++
#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define endl '\n'

ll n, k;
vector<ll> a, b, q, tmp;
ll merge_sort(ll l, ll r)
{
    if (l >= r)
        return 0;
    ll mid = (l + r) / 2;
    ll ans = merge_sort(l, mid) + merge_sort(mid + 1, r);
    ll i = l, j = mid + 1, k = 0;

    while (i <= mid && j <= r)
    {
        if (q[i] <= q[j])
            tmp[k++] = q[i++];
        else
        {
            ans += (mid - i + 1);
            tmp[k++] = q[j++];
        }
    }

    while (i <= mid)
        tmp[k++] = q[i++];
    while (j <= r)
        tmp[k++] = q[j++];

    for (int i = l, j = 0; i <= r; i++, j++)
        q[i] = tmp[j];
    return ans;
}
ll cnt(ll mid)
{
    // 构造新数组
    for (int i = 1; i <= n; i++)
        b[i] = a[i] - mid;
    // 上一次归并排序改变了 q 的顺序
    q[0] = 0;
    for (int i = 1; i <= n; i++)
        q[i] = q[i - 1] + b[i];

    ll ans = merge_sort(0, n);
    return ans;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    ll mx = -1, mi = 2e9;
    cin >> n >> k;
    a.resize(n + 1);
    b.resize(n + 1);
    q.resize(n + 1);
    tmp.resize(n + 1);
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
        mx = max(mx, a[i]);
        mi = min(mi, a[i]);
    }

    ll l = mi, r = mx;
    while (l < r)
    {
        ll mid = r - (r - l) / 2;
        if (cnt(mid) < k)
            l = mid;
        else
            r = mid - 1;
    }
    cout << l << endl;

    return 0;
}
```
