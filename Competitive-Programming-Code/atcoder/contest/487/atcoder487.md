# AtCoder Beginner Contest 487

[AtCoder Beginner Contest 487 题目列表](https://atcoder.jp/contests/abc487/tasks)

### **A - Inch** ([原题](https://atcoder.jp/contests/abc487/tasks/abc487_a))

**题意**

两个人的身高分别是 $A$ 英寸和 $B$ 厘米，$1$ 英寸等于 $2.54$ 厘米。若第一个人更高，输出字母 `A`，否则输出字母 `B`。题目保证两人身高不同。

**思路**

把 $A$ 英寸换算成 $2.54A$ 厘米，与 $B$ 比较。两边同乘 $100$，就可以用整数比较 $254A$ 和 $100B$。

时间复杂度和额外空间复杂度均为 `O(1)`。

```c++
#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int a, b;
    cin >> a >> b;
    cout << (254 * a > 100 * b ? 'A' : 'B') << '\n';
    return 0;
}
```

### **B - D/vided by 2** ([原题](https://atcoder.jp/contests/abc487/tasks/abc487_b))

**题意**

高桥吃第一片面包获得 $A$ 点满足度，之后每片面包的满足度都是前一片的一半。求总满足度达到至少 $B$ 所需的最少面包片数。无法达到时输出 `-1`。

**思路**

吃完 $n$ 片后的总满足度是等比数列的前 $n$ 项和。

$$
S_n=A+\frac{A}{2}+\cdots+\frac{A}{2^{n-1}}
=2A-\frac{A}{2^{n-1}}.
$$

任意有限的 $n$ 都有 $S_n<2A$，所以 $B\ge 2A$ 时直接输出 `-1`。若 $B<2A$，将 $S_n\ge B$ 改写为

$$
(2A-B)\cdot 2^{n-1}\ge A.
$$

令 `gap = 2 * a - b`，从 $n=1$ 开始，每多吃一片就把 `gap` 乘 $2$。第一次达到 $A$ 时的片数就是答案。若 $A\ge B$，初始的 `gap` 已经至少为 $A$，答案就是 $1$。

`gap` 最小从 $1$ 开始翻倍，时间复杂度为 `O(1 + log A)`，额外空间复杂度为 `O(1)`。

```c++
#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int a, b;
    cin >> a >> b;

    int gap = 2 * a - b;
    if (gap <= 0)
    {
        cout << -1 << '\n';
        return 0;
    }

    int ans = 1;
    while (gap < a)
    {
        gap *= 2;
        ans++;
    }
    cout << ans << '\n';
    return 0;
}
```

### **C - Melonpan** ([原题](https://atcoder.jp/contests/abc487/tasks/abc487_c))

**题意**

给定一个 $N\times N$ 的网格，每格有一个硬度。高桥从左上角开始吃，每次只能吃与上一格共边、且还没吃过的一格。第偶数个吃的格子必须比上一格软，第奇数个吃的格子（起点除外）必须比上一格硬。求吃到右下角时最少吃多少格，包含起点和终点。无法到达时输出 `-1`。

**思路**

把网格看成棋盘，按 $r+c$ 的奇偶性染成两种颜色。每走一步，$r+c$ 的奇偶性都会翻转，吃过的格子数也增加 $1$。因此，同一个格子无论从哪条路到达，它被吃时的次序**奇偶性**都是固定的。以 $1$ 为下标时，$r+c$ 为偶数的格子一定在奇数次被吃，$r+c$ 为奇数的格子一定在偶数次被吃。

于是，从一个格子出发需要找更软还是更硬的邻格，只取决于当前格子。可以把每个格子看作一个顶点，把符合硬度条件的一步看作一条有向边。最短路不会重复顶点，因为重复时可以删去两次到达同一顶点之间的环，所以这条最短路也满足每格至多吃一次的限制。

用 BFS 求最短路，令 `dist[1][1] = 1`，表示起点已经吃了。若下一格被吃的次序 `dist[r][c] + 1` 为偶数，就只走向更软的邻格，否则只走向更硬的邻格。第一次入队时记录距离，每个格子只入队一次。若 $N=1$，答案就是起点本身，对应 $1$。

每格最多检查四个邻格，时间复杂度和空间复杂度均为 `O(N^2)`。

```c++
#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<vector<int>> a(n + 1, vector<int>(n + 1));
    for (int r = 1; r <= n; r++)
        for (int c = 1; c <= n; c++)
            cin >> a[r][c];

    const int dr[] = {-1, 1, 0, 0};
    const int dc[] = {0, 0, -1, 1};
    vector<vector<int>> dist(n + 1, vector<int>(n + 1, -1));
    queue<pair<int, int>> q;
    dist[1][1] = 1;
    q.push({1, 1});

    while (!q.empty())
    {
        auto [r, c] = q.front();
        q.pop();
        int next = dist[r][c] + 1;

        for (int d = 0; d < 4; d++)
        {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 1 || nr > n || nc < 1 || nc > n || dist[nr][nc] != -1)
                continue;

            bool can_eat = next % 2 == 0 ? a[nr][nc] < a[r][c] : a[nr][nc] > a[r][c];
            if (can_eat)
            {
                dist[nr][nc] = next;
                q.push({nr, nc});
            }
        }
    }

    cout << dist[n][n] << '\n';
    return 0;
}
```

### **D - Two stamps** ([原题](https://atcoder.jp/contests/abc487/tasks/abc487_d))

**题意**

给定印章覆盖的坐标集合 $S$ 和目标黑格集合 $T$。每盖一次印章，可以选一个整数平移向量 $v$，将 $S+v$ 中的格子涂黑。最多盖两次，允许两次覆盖同一个格子。求一种使最终黑格集合恰好为 $T$ 的盖法，无解输出 `-1`。

**思路**

把坐标按字典序排序，先比较行，再比较列。记 $s_{\min},s_{\max}$ 为 $S$ 中的首尾坐标，$t_{\min},t_{\max}$ 为 $T$ 中的首尾坐标。

所有点加上同一个向量后，任意两个点的字典序大小关系都保持不变。因此，如果某次盖章覆盖了 $t_{\min}$，这次盖章的最小点就必须是 $t_{\min}$。否则这次盖章还会涂黑一个比 $t_{\min}$ 更小的点，这个点必然在 $T$ 外。于是这次平移只能是 $v_1=t_{\min}-s_{\min}$。同理，覆盖 $t_{\max}$ 的平移只能是 $v_2=t_{\max}-s_{\max}$。

- 若 $v_1\ne v_2$，两个端点必须由不同的盖章操作覆盖。只有两次操作可用，因此直接用这两个向量检查并集。
- 若 $v_1=v_2$，这次平移已经覆盖两个端点。假设还有第二次盖章，它平移后的最小点必须不小于 $t_{\min}$，最大点必须不大于 $t_{\max}$。将两条条件分别减去 $s_{\min}$ 和 $s_{\max}$，就得到其平移向量同时 $\ge v_1$ 且 $\le v_2$（均按字典序），因此只能重复同一次平移。

将两次盖章生成的坐标排序、去重，然后与排好序的 $T$ 比较。完全相等时输出平移向量，若两个向量相同就只输出一次。

时间复杂度为 `O(N log N + M log M)`，空间复杂度为 `O(N + M)`。

```c++
#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> s(n), t(m);
    for (auto &[r, c] : s)
        cin >> r >> c;
    for (auto &[r, c] : t)
        cin >> r >> c;
    sort(s.begin(), s.end());
    sort(t.begin(), t.end());

    pair<int, int> v1{
        t.front().first - s.front().first,
        t.front().second - s.front().second
    };
    pair<int, int> v2{
        t.back().first - s.back().first,
        t.back().second - s.back().second
    };

    vector<pair<int, int>> painted;
    painted.reserve(2 * n);
    for (auto [r, c] : s)
    {
        painted.push_back({r + v1.first, c + v1.second});
        painted.push_back({r + v2.first, c + v2.second});
    }
    sort(painted.begin(), painted.end());
    painted.erase(unique(painted.begin(), painted.end()), painted.end());

    if (painted != t)
    {
        cout << -1 << '\n';
        return 0;
    }

    cout << (v1 == v2 ? 1 : 2) << '\n';
    cout << v1.first << ' ' << v1.second << '\n';
    if (v1 != v2)
        cout << v2.first << ' ' << v2.second << '\n';
    return 0;
}
```

### **E - D//v//sible** ([原题](https://atcoder.jp/contests/abc487/tasks/abc487_e))

**题意**

给定 $A,B,K$，考虑所有十进制下只由数字 `9` 组成的正整数。从中找出能被 $A$ 整除、同时不能被 $B$ 整除的数。若至少有 $K$ 个，输出第 $K$ 小的数对 $998244353$ 取模的结果，否则输出 `-1`。其中 $2\le A,B\le 10^6$，$1\le K\le 10^{12}$。

**思路**

#### 1. 用位数表示全 9 数

设 $X_L$ 是恰好有 $L$ 位的全 9 数，其中 $L\ge 1$。有

$$
X_L=\underbrace{99\ldots 9}_{L\text{ 位}}=10^L-1.
$$

$X_L$ 随着 $L$ 严格增加，所以第 $K$ 小的数对应第 $K$ 小的合法位数。对任意模数 $m$，

$$
m\mid X_L \quad\Longleftrightarrow\quad 10^L\equiv 1\pmod m.
$$

如果 $m$ 含有质因子 $2$ 或 $5$，末位是 `9` 的 $X_L$ 永远无法被 $m$ 整除。因此，$A$ 含有 $2$ 或 $5$ 时可以直接输出 `-1`。若 $A$ 与 $10$ 互质、$B$ 含有 $2$ 或 $5$，所有能被 $A$ 整除的数都满足「不能被 $B$ 整除」。

#### 2. 求第一次出现余数 1 的位置

当 $\gcd(10,m)=1$ 时，记 $d_m$ 为满足 $10^{d_m}\equiv 1\pmod m$ 的最小正整数，也就是 $10$ 模 $m$ 的乘法阶。

**为什么一定会回到余数 $1$？** $10^0,10^1,\ldots,10^{m-1}$ 模 $m$ 后都非零。$m$ 项只有 $m-1$ 种可能的余数，所以一定存在 $0\le i<j\le m-1$，使 $10^i\equiv 10^j\pmod m$。因为 $10^i$ 和 $m$ 互质，可以在同余式中约掉 $10^i$，得到 $10^{j-i}\equiv 1\pmod m$。因此 $d_m$ 一定存在，且 $d_m\le m-1$。

**为什么合法位数恰好是 $d_m$ 的倍数？** 如果 $L$ 是 $d_m$ 的倍数，$10^L$ 就是 $10^{d_m}$ 的若干次方，模 $m$ 后等于 $1$。反过来，把 $L$ 写成 $u d_m+r$，其中 $0\le r<d_m$。这时

$$
10^L=(10^{d_m})^u\cdot 10^r\equiv 10^r\pmod m.
$$

若 $10^L\equiv 1\pmod m$，就有 $10^r\equiv 1\pmod m$。如果 $r>0$，就找到了比 $d_m$ 更小的正指数，与其定义矛盾。因此只能有 $r=0$。综上，$m\mid X_L$ 当且仅当 $d_m\mid L$。

代码中的 `order10(m)` 从 `rem = 1` 开始，每次执行 `rem = rem * 10 % m`，对应把指数加 $1$。第一次**更新后**得到 $1$ 时，累计次数就是 $d_m$。初始的 $1$ 对应 $10^0$，所以要先乘一次再检查。

#### 3. 在 $A$ 的候选中找出需要丢掉的项

在 $A$ 与 $10$ 互质的情况下，令 $d_A$ 为 $10$ 模 $A$ 的乘法阶。那么所有能被 $A$ 整除的候选位数依次为

$$
d_A,\ 2d_A,\ 3d_A,\ \ldots
$$

用 $t$ 表示上面序列中的下标，从 $1$ 开始，对应位数 $L=d_A t$。如果 $B$ 含有 $2$ 或 $5$，所有候选都合法，直接令 $t=K$。

如果 $B$ 与 $10$ 也互质，求出它对应的 $d_B$。第 $t$ 项要被丢掉，当且仅当 $d_B\mid d_A t$。令

$$
g=\gcd(d_A,d_B),\qquad d_A=g p,\qquad d_B=g q.
$$

约去 $g$ 后，条件变成 $q\mid p t$。由于 $\gcd(p,q)=1$，$q$ 的所有质因子及其所需的幂只能由 $t$ 提供，因此

$$
d_B\mid d_A t
\quad\Longleftrightarrow\quad
q\mid t,\qquad q=\frac{d_B}{\gcd(d_A,d_B)}.
$$

若 $q=1$，每个候选都同时被 $B$ 整除，输出 `-1`。若 $q>1$，每 $q$ 个候选恰好丢掉最后一个，因而有无穷多个合法项。

#### 4. 直接定位第 $K$ 个合法项

当 $q>1$ 时，候选下标可以分成 $[1,q],[q+1,2q],\ldots$。每组保留前 $q-1$ 项，最后一项跳过。为了避免 $K$ 恰好等于 $q-1$ 的倍数时算到下一组，先将编号 $K$ 转成从 $0$ 开始的下标 $K-1$，再做整除和取余。

$$
u=\left\lfloor\frac{K-1}{q-1}\right\rfloor,\qquad
r=(K-1)\bmod(q-1).
$$

$u$ 是目标之前已经跨过的完整组数，每组在原候选序列中占 $q$ 个位置。目标是当前组内第 $r+1$ 个候选，因此

$$
t=uq+r+1
=K+u
=K+\left\lfloor\frac{K-1}{q-1}\right\rfloor.
$$

也可以从计数的角度理解。到下标 $t$ 为止，一共有 $t$ 个候选，其中 $\lfloor t/q\rfloor$ 个被丢掉，所以合法项数是 $t-\lfloor t/q\rfloor$。对上面算出的 $t=uq+r+1$，有 $1\le r+1\le q-1$，因此 $t$ 本身合法，且前 $t$ 个候选恰好有 $t-u=K$ 个合法项。

同目录的 `e.cpp` 用 `x = k + (k - 1) / (q - 1)` 计算这里的 $t$。若直接用 $K$ 除以 $q-1$ 分组，余数为 $0$ 时要回到上一组的最后一个保留项，余数非零时取当前组内对应的位置。用 $K-1$ 分组可以统一处理这两种情况。

#### 5. 用样例检查分组边界

样例 1 中，$A=11$，$B=37$，$K=3$。模 $11$ 的余数从 $1$ 出发依次是 $10,1$，所以 $d_A=2$。模 $37$ 的余数依次是 $10,26,1$，所以 $d_B=3$。因此 $q=3/\gcd(2,3)=3$。

| 候选下标 $t$ | 位数 $L=2t$ | 是否保留 |
| --- | --- | --- |
| $1$ | $2$ | 保留，第 $1$ 项 |
| $2$ | $4$ | 保留，第 $2$ 项 |
| $3$ | $6$ | 丢掉，$6$ 是 $d_B=3$ 的倍数 |
| $4$ | $8$ | 保留，第 $3$ 项 |

每组有两个合法项。若求第 $2$ 项，$K-1=1$，还在第一组，得到 $t=2$。样例求第 $3$ 项，$K-1=2$，正好跨过一组，因此 $t=3+\lfloor 2/2\rfloor=4$。答案是 $X_8=99999999$。

#### 6. 快速幂与整数范围

算出 $t$ 后，合法位数是 $L=d_A t$。用二进制快速幂求 $10^L\bmod 998244353$，最后减 $1$ 并对结果取模。整个过程只保存指数和余数。`e.cpp` 中的快速幂结果可以直接减 $1$，因为 $10$ 与 $998244353$ 互质，$10^L$ 对这个模数的余数一定至少是 $1$。

- 当 $B$ 含有 $2$ 或 $5$ 时，$t=K$。其余有解情况有 $q\ge 2$，所以 $t\le K+(K-1)=2K-1$。
- $d_A<A\le 10^6$，$K\le 10^{12}$，故 $L<2\times 10^{18}$，可以用 `long long` 保存。快速幂中两个模内余数的乘积小于 $998244353^2<10^{18}$，也在 `long long` 范围内。
- 求乘法阶最多循环 $d_A$ 次和 $d_B$ 次，求最大公约数和快速幂分别需要 `O(log min(A, B))` 和 `O(log L)` 时间。总时间复杂度可写作 `O(A + B + log L)`，其中 `O(log L)` 仅在有解时产生。额外空间复杂度为 `O(1)`。

```c++
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = 998244353;

// 调用时保证 m 与 10 互质。
ll order10(ll m)
{
    ll rem = 1;
    ll len = 0;
    do
    {
        rem = rem * 10 % m;
        len++;
    } while (rem != 1);
    return len;
}

ll pow10(ll exponent)
{
    ll base = 10;
    ll result = 1;
    while (exponent > 0)
    {
        if (exponent & 1)
            result = result * base % MOD;
        base = base * base % MOD;
        exponent >>= 1;
    }
    return result;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    ll a, b, k;
    cin >> a >> b >> k;

    if (a % 2 == 0 || a % 5 == 0)
    {
        cout << -1 << '\n';
        return 0;
    }

    ll da = order10(a);
    ll t = k;
    if (b % 2 != 0 && b % 5 != 0)
    {
        ll db = order10(b);
        ll q = db / gcd(da, db);
        if (q == 1)
        {
            cout << -1 << '\n';
            return 0;
        }
        t += (k - 1) / (q - 1);
    }

    ll len = da * t;
    cout << (pow10(len) + MOD - 1) % MOD << '\n';
    return 0;
}
```
