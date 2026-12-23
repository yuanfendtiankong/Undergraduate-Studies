# AtCoder Beginner Contest 486

[AtCoder Beginner Contest 486 题目列表](https://atcoder.jp/contests/abc486/tasks)

### **A - Phonetic Alphabet** ([原题](https://atcoder.jp/contests/abc486/tasks/abc486_a))

**题意**

给定一个长度为 $N$ 的字符串 $S$，其中只包含大写字母 `A`、`B`、`C`。把它们分别替换为 `Alpha`、`Bravo`、`Charlie`，按原顺序输出，单词之间用空格分隔。

**思路**

用 `cin >> ch` 依次读入 $N$ 个字符，每读到一个字符就输出对应的单词。例如 `BAC` 会输出 `Bravo Alpha Charlie`。

时间复杂度为 `O(N)`，额外空间复杂度为 `O(1)`。

```c++
#include <bits/stdc++.h>

using namespace std;
#define endl "\n"
#define ll long long
#define pii pair<int, int>
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        char ch;
        cin >> ch;
        if (ch == 'A')
            cout << "Alpha ";
        if (ch == 'B')
            cout << "Bravo ";
        if (ch == 'C')
            cout << "Charlie ";
    }

    return 0;
}
```

### **B - Player Substitution** ([原题](https://atcoder.jp/contests/abc486/tasks/abc486_b))

**题意**

比赛开始时有 $N$ 名球员在场上，球衣号码为 $A_1,\ldots,A_N$。接下来按顺序进行 $M$ 次换人，第 $i$ 次把场上的 $X_i$ 号球员换成替补席上的 $Y_i$ 号球员。求比赛结束时在场球员的号码，按升序输出。

**思路**

用数组 `ans` 保存当前在场球员的号码。每次换人时找到 $X_i$，把它直接改成 $Y_i$。题目保证 $X_i$ 此时在场、$Y_i$ 此时不在场，找到一处后就可以结束这次查找。

换人要按输入顺序模拟，因为刚上场的球员也可能在后续操作中被换下。全部操作完成后，将数组排序并输出。

每次查找最多扫描 $N$ 个号码，最后排序一次。时间复杂度为 `O(NM + N log N)`，空间复杂度为 `O(N)`。

```c++
#include <bits/stdc++.h>

using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, m;
    cin >> n >> m;
    vector<int> ans(n);
    for (int i = 0; i < n; i++)
        cin >> ans[i];

    for (int i = 0; i < m; i++)
    {
        int x, y;
        cin >> x >> y;
        for (int j = 0; j < n; j++)
            if (ans[j] == x)
            {
                ans[j] = y;
                break;
            }
    }
    sort(ans.begin(), ans.end());

    for (auto x : ans)
        cout << x << " ";
    cout << endl;

    return 0;
}
```

### **C - Skip Lighting** ([原题](https://atcoder.jp/contests/abc486/tasks/abc486_c))

**题意**

有 $N$ 盏灯从左到右排成一行，起初全部熄灭。一次操作可以先选任意一盏灯，再选若干盏灯，每次都选上一盏灯右边第 $K$ 个位置的灯，最后同时点亮选中的灯。已亮的灯可以再次被选中。给定目标字符串 $S$，其中 `o` 表示亮灯，`.` 表示熄灯，求达到目标状态需要的最少操作次数。

**思路**

把下标按模 $K$ 的余数分组，同组的灯相邻下标相差 $K$。一次操作能点亮同一组中的一段连续的灯。目标为 `.` 的灯必须始终熄灭，所以它会把所在组的 `o` 分成若干段。每段里的灯可以用一次操作全部点亮，而跨过 `.` 会误点亮这盏灯，因此每段至少需要一次操作。

只需统计每段的起点。对于位置 $i$，如果 $S_i$ 是 `o`，且 $i-K<1$ 或 $S_{i-K}$ 是 `.`，它就是所在组的一段的起点。

例如 $N=7$、$K=2$，目标为 `o.o...o`。奇数位置上的状态依次为 `o`、`o`、`.`、`o`，所以要分别点亮第 $1$、$3$ 盏灯和第 $7$ 盏灯，共操作两次。

扫描字符串一次，时间复杂度为 `O(N)`。保存字符串需要 `O(N)` 空间，额外空间复杂度为 `O(1)`。

```c++
#include <bits/stdc++.h>

using namespace std;
#define endl "\n"
#define ll long long
#define pii pair<int, int>
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, k;
    cin >> n >> k;

    string str;
    cin >> str;
    str = " " + str;

    int ans = 0, pos = -1;
    for (int i = 1; i <= n; i++)
    {
        if (str[i] == 'o' && (i - k < 1 || str[i - k] == '.'))
            ans++;
    }
    cout << ans << endl;
    return 0;
}
```

### **D - Monsters** ([原题](https://atcoder.jp/contests/abc486/tasks/abc486_d))

**题意**

高桥初始等级为 $1$，依次遇到 $N$ 只怪物。第 $i$ 只怪物的等级为 $L_i$。如果高桥当前等级至少为 $L_i$，他可以消耗 $P_i$ 点体力击败它，等级随之升 $1$。他也可以跳过怪物，等级和体力消耗都不变。求击败第 $N$ 只怪物所需的最少体力，无法击败时输出 `-1`。

**思路**

处理完前 $i$ 只怪物时，只要知道已经击败了 $j$ 只，就能确定当前等级是 $1+j$。后续能否打某只怪物只取决于当前等级，所以对同一个 $i$ 和 $j$，保留体力消耗最小的方案即可。

令 $dp[i][j]$ 表示处理完前 $i$ 只怪物、恰好击败 $j$ 只时的最少体力消耗。初始 `dp[0][0] = 0`，其余状态为无穷大。对于前 $N-1$ 只怪物，从 $dp[i-1][j]$ 出发有两种转移。

- 跳过第 $i$ 只怪物，用 $dp[i-1][j]$ 更新 $dp[i][j]$。
- 若 $1+j\ge L_i$，可以击败第 $i$ 只怪物，用 $dp[i-1][j]+P_i$ 更新 $dp[i][j+1]$。

最后一只怪物必须击败，因此枚举处理完前 $N-1$ 只时的击败数量 $j$，只考虑 $1+j\ge L_N$ 的情况，取 $dp[N-1][j]+P_N$ 的最小值。如果没有可达状态满足等级要求，就输出 `-1`。当 $N=1$ 时，直接由 $dp[0][0]$ 判断初始等级能否击败唯一的怪物。

共有 `O(N^2)` 个状态，每个状态最多有两种转移，二维 DP 的时间复杂度和空间复杂度均为 `O(N^2)`。代码按 $N$ 的上限开表并初始化。累计体力最多为 $6000\times10^9$，因此用 `long long` 保存。

```c++
#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define pii pair<int, int>
const int N = 6001;
ll dp[N][N];
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> l(n + 1);
    vector<int> p(n + 1);

    for (int i = 1; i <= n; i++)
        cin >> l[i] >> p[i];

    memset(dp, 0x3f, sizeof(dp));
    dp[0][0] = 0;
    for (int i = 1; i < n; i++)
    {
        for (int j = 0; j < i; j++)
        {
            dp[i][j] = min(dp[i][j], dp[i - 1][j]);
            if (1 + j >= l[i])
                dp[i][j + 1] = min(dp[i][j + 1], dp[i - 1][j] + p[i]);
        }
    }

    ll ans = 1e18;
    for (int j = 0; j <= n - 1; j++)
        if (1 + j >= l[n])
            ans = min(ans, dp[n - 1][j] + p[n]);
    cout << (ans == 1e18 ? -1 : ans) << endl;

    return 0;
}
```

### **E - Increasing Walk** ([原题](https://atcoder.jp/contests/abc486/tasks/abc486_e))

**题意**

给定一张有 $N$ 个顶点、$M$ 条边的无向带权图。可以从任意顶点出发，沿边行走，允许重复经过顶点。要求经过的边权按行走顺序严格递增，求边权之和的最大值。共有 $T$ 组数据，每组分别输出答案。

**思路**

将所有边按边权从小到大排序，把边权相同的边放在一组。处理权值为 $c$ 的一组边之前，`dp[x]` 表示只使用权值小于 $c$ 的边、在顶点 $x$ 结束的合法走法的最大权值和。所有 `dp[x]` 初始为 $0$，表示可以从任意顶点出发。

对组内的无向边 $(u,v,c)$，如果最后一步从 $v$ 走到 $u$，就用 `dp[v] + c` 更新 `ndp[u]`。反向行走同理，用 `dp[u] + c` 更新 `ndp[v]`。组内所有转移都读上一组结束时的 `dp`，等整组算完后，再把 `ndp` 的结果合并回 `dp`。只需要遍历组内边的端点来合并。

例如有两条边 $1\!-\!2$ 和 $2\!-\!3$，边权都是 $5$。如果处理第一条边后立刻更新 `dp[2]`，第二条边就可能把 $5+5=10$ 算进去。两条边的权值相等，不能连续走，因此这一组应当只得到 $5$。

代码中的 `ndp` 可以跨组复用。每组结束后，端点的 `ndp[x]` 已经合并进 `dp[x]`，因此旧的 `ndp[x]` 不会超过当前 `dp[x]`。下一组再取最大值时，旧值不会影响答案，也省去了逐组清空数组的开销。处理完所有边后，取所有顶点的 `dp` 最大值。

每组数据的时间复杂度为 `O(N + M log M)`，空间复杂度为 `O(N + M)`。边权之和可能超过 `int` 的范围，使用 `long long` 保存。

```c++
#include <bits/stdc++.h>

using namespace std;
#define pii pair<int, int>
#define ll long long
#define endl '\n'

void solve()
{
    int n, m;
    cin >> n >> m;

    vector<tuple<int, int, int>> e;
    for (int i = 1; i <= m; i++)
    {
        int u, v, c;
        cin >> u >> v >> c;
        e.push_back({c, u, v});
    }

    sort(e.begin(), e.end());

    vector<ll> dp(n + 1, 0);
    vector<ll> ndp(n + 1, 0);

    for (int i = 0; i < m;)
    {
        int j = i;

        while (j < m && get<0>(e[j]) == get<0>(e[i]))
            j++;

        for (int k = i; k < j; k++)
        {
            auto [c, u, v] = e[k];

            ndp[u] = max(ndp[u], dp[v] + c);
            ndp[v] = max(ndp[v], dp[u] + c);
        }
        for (int k = i; k < j; k++)
        {
            auto [c, u, v] = e[k];

            dp[u] = max(dp[u], ndp[u]);
            dp[v] = max(dp[v], ndp[v]);
        }

        i = j;
    }

    ll ans = *max_element(dp.begin(), dp.end());
    cout << ans << endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    while (T--)
    {
        solve();
    }

    return 0;
}
```
