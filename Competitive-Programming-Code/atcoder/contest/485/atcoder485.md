# AtCoder Beginner Contest 485

比赛题目：[AtCoder Beginner Contest 485](https://atcoder.jp/contests/abc485/tasks)

### **A - Same Side** ([原题](https://atcoder.jp/contests/abc485/tasks/abc485_a))

题意：数轴上有三个互不重合的位置：家在坐标 $0$，超市在坐标 $A$，车站在坐标 $B$。判断超市和车站是否位于家的同一侧。

思路：由于 $A$、$B$ 都不为 $0$，它们同号时位于原点同一侧，异号时位于两侧。代码判断 $A\times B>0$，成立输出 `Yes`，否则输出 `No`。

时间复杂度和空间复杂度均为 `O(1)`。

```c++
#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define endl '\n'
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int a, b;
    cin >> a >> b;
    cout << (a * b > 0 ? "Yes" : "No") << endl;

    return 0;
}
```

### **B - Faucets and Drains** ([原题](https://atcoder.jp/contests/abc485/tasks/abc485_b))

题意：水槽有 $N$ 个水龙头和 $M$ 个排水口，其中恰好一个堵塞。给定一个由 `o` 和 `x` 组成的 $N\times M$ 表格：从水龙头 $i$ 注水时，水能从排水口 $j$ 流出记为 `o`，否则记为 `x`。根据表格找出堵塞的水龙头或排水口。

思路：如果第 $i$ 个水龙头堵塞，从它注水时水不会流到任何排水口，因此第 $i$ 行全是 `x`。如果第 $j$ 个排水口堵塞，所有水龙头注水都无法从它排出，因此第 $j$ 列全是 `x`。

代码先逐行检查是否存在全为 `x` 的行；若找到，就输出 `Faucet` 和行号。否则逐列检查全为 `x` 的列，输出 `Drain` 和列号。题目保证答案唯一。

检查整个表格一次，时间复杂度为 `O(NM)`；保存表格的空间复杂度为 `O(NM)`。

```c++
#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define endl '\n'
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;
    char mp[128][128];
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            cin >> mp[i][j];

    int i, j;
    for (i = 1; i <= n; i++)
    {
        int cnt = 0;
        for (j = 1; j <= m; j++)
            if (mp[i][j] == 'x')
                cnt++;
        if (cnt == m)
        {
            cout << "Faucet " << i << endl;
            return 0;
        }
    }

    for (i = 1; i <= m; i++)
    {
        int cnt = 0;
        for (j = 1; j <= n; j++)
            if (mp[j][i] == 'x')
                cnt++;
        if (cnt == n)
        {
            cout << "Drain " << i << endl;
            return 0;
        }
    }
    return 0;
}
```

### **C - Different Neighbor** ([原题](https://atcoder.jp/contests/abc485/tasks/abc485_c))

题意：数轴上坐标 $1,2,\ldots,N$ 各有一个点，点 $i$ 的颜色为 $C_i$。对每个点，求与它颜色不同的点中距离最近的距离。题目保证至少出现两种颜色。

思路：把相邻且颜色相同的点划分成最大连续段 $[l,r]$。对段内的点 $i$，最近的异色点只可能是该段紧邻的左侧点 $l-1$ 或右侧点 $r+1$；如果某一侧超出数轴范围，就只考虑另一侧。因此：

- 若 $l=1$，答案为 $(r+1)-i$。
- 若 $r=N$，答案为 $i-(l-1)$。
- 否则，答案为两侧距离的较小值，即 $\min(i-l+1,r-i+1)$。

代码依次找出每个最大连续段，并按上述公式为段内每个点赋值。每个点只处理一次，时间复杂度为 `O(N)`，空间复杂度为 `O(N)`。

```c++
#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define endl '\n'
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<int> c(n + 1);
    vector<pair<int, int>> pos;
    for (int i = 1; i <= n; i++)
        cin >> c[i];

    vector<int> ans(n + 1);
    int l = 1;
    while (l <= n)
    {
        int r = l;
        while (r < n && c[r + 1] == c[l])
            r++;
        for (int i = l; i <= r; i++)
        {
            if (l == 1)
                ans[i] = r + 1 - i;
            else if (r == n)
                ans[i] = i - l + 1;
            else
                ans[i] = min(i - l + 1, r - i + 1);
        }
        l = r + 1;
    }
    for (int i = 1; i <= n; i++)
        cout << ans[i] << " ";

    return 0;
}
```

### **D - ABC|ABC|ABC** ([原题](https://atcoder.jp/contests/abc485/tasks/abc485_d))

题意：给定一个只包含 `A`、`B`、`C` 的字符串 $S$。选择两个切分位置，将它分成三个非空连续子串，求有多少种切分方式能使三个子串都包含 `A`、`B`、`C`。

思路：枚举第一段的右端点 $i$。第一段必须已经包含三种字符，否则该切分无效。

接下来确定第二段最早可能的右端点。分别在 $i$ 之后查找 `A`、`B`、`C` 第一次出现的位置，取三者最大值 `posl`。当第二段右端点 $j\ge posl$ 时，第二段一定包含三种字符。

还需要保证第三段也包含三种字符。代码从右向左扫描后缀，找到最靠右的起点 $k$，使 $S_k\ldots S_N$ 包含 `A`、`B`、`C`，并令 `posr=k-1`。那么第二段右端点必须满足 $j\le posr$，这样第三段 $S_{j+1}\ldots S_N$ 仍包含三种字符。因此固定 $i$ 后，合法的第二段右端点数量为 `posr - posl + 1`（当 `posl <= posr` 时）。

`qa`、`qb`、`qc` 分别记录三种字符的前缀出现次数，用 `lower_bound` 找到每种字符在 $i$ 之后的首次出现位置。枚举 $i$ 时进行常数次二分，时间复杂度为 `O(N log N)`，空间复杂度为 `O(N)`。答案使用 `long long` 保存。

```c++
#include <bits/stdc++.h>

using namespace std;
#define ll long long
#define endl '\n'

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<int> qa(n + 1, 0), qb(n + 1, 0), qc(n + 1, 0);
    vector<int> sa(n + 2, 0), sb(n + 2, 0), sc(n + 2, 0);
    string str;
    cin >> str;
    str = " " + str;
    for (int i = 1; i <= n; i++)
    {
        if (str[i] == 'A')
            qa[i] = qa[i - 1] + 1;
        else
            qa[i] = qa[i - 1];
        if (str[i] == 'B')
            qb[i] = qb[i - 1] + 1;
        else
            qb[i] = qb[i - 1];
        if (str[i] == 'C')
            qc[i] = qc[i - 1] + 1;
        else
            qc[i] = qc[i - 1];
    }

    for (int i = n; i >= 1; i--)
    {
        if (str[i] == 'A')
            sa[i] = sa[i + 1] + 1;
        else
            sa[i] = sa[i + 1];
        if (str[i] == 'B')
            sb[i] = sb[i + 1] + 1;
        else
            sb[i] = sb[i + 1];
        if (str[i] == 'C')
            sc[i] = sc[i + 1] + 1;
        else
            sc[i] = sc[i + 1];
    }

    int posr = -1;
    for (int i = n; i >= 1; i--)
    {
        if (sa[i] > 0 && sb[i] > 0 && sc[i] > 0)
        {
            posr = i - 1;
            break;
        }
    }
    ll ans = 0;
    for (int i = 1; i <= n - 2; i++)
    {
        if (qa[i] == 0 || qb[i] == 0 || qc[i] == 0)
            continue;
        int a = lower_bound(qa.begin() + i, qa.end(), qa[i] + 1) - qa.begin();
        int b = lower_bound(qb.begin() + i, qb.end(), qb[i] + 1) - qb.begin();
        int c = lower_bound(qc.begin() + i, qc.end(), qc[i] + 1) - qc.begin();
        int posl = max({a, b, c});
        if (posl <= posr)
            ans += posr - posl + 1;
    }
    cout << ans << endl;

    return 0;
}
```

### **E - Colorful Route** ([原题](https://atcoder.jp/contests/abc485/tasks/abc485_e))

题意：有 $N$ 个城市和 $M$ 条有向道路，每条路有一种颜色。从城市 $1$ 出发前往城市 $N$，不能连续经过两条同色的路。求最少经过多少条路；如果无法到达，输出 $-1$。

思路：到达同一个城市时，上一条路的颜色不同，接下来能走的路也可能不同，所以 BFS 状态需要同时记录“当前城市”和“上一条路的颜色”。每走一条颜色不同于上一条路的边，就进入下一层；因此 BFS 第一次到达城市 $N$ 时，经过的道路数就是最少值。

如果把每个城市的所有“上一条路颜色”状态都保存下来，转移时可能反复扫描出边。实际上，每个城市只需要保留**最先到达的两种不同颜色**。BFS 按道路数递增地处理状态。对于一条颜色为 $c$ 的出边：

- 如果已记录的第一种颜色不是 $c$，就可以从这个状态走这条边。
- 如果第一种颜色是 $c$，第二种颜色一定与它不同，可以从第二种状态走这条边。

所以两种已记录颜色中总有一种能走任意给定颜色的出边。并且，被忽略的第三种及之后的颜色状态不会比这两种更早到达，无法带来更短的路线。代码用 `col1`、`col2` 记录每个城市已入队的前两种不同颜色；起点的上一条路颜色记作 `-1`，表示第一步不受颜色限制。

每个城市最多入队两种颜色状态（起点还会有一个初始的无颜色状态），每种状态至多扫描一次该城市的出边。时间复杂度为 `O(N + M)`，空间复杂度为 `O(N + M)`。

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
    vector<vector<pii>> g(n + 1);

    for (int i = 1; i <= m; i++)
    {
        int u, v, c;
        cin >> u >> v >> c;
        g[u].push_back({v, c});
    }

    queue<pii> q;
    int step = 0;
    q.push({1, -1});
    vector<int> col1(n + 1, -1);
    vector<int> col2(n + 1, -1);
    while (!q.empty())
    {
        int num = q.size();

        for (int i = 0; i < num; i++)
        {
            auto [u, c] = q.front();
            q.pop();

            if (u == n)
            {
                cout << step << endl;
                return 0;
            }

            for (auto [v, col] : g[u])
            {
                if (col == c)
                    continue;

                if (col1[v] == -1)
                {
                    col1[v] = col;
                    q.push({v, col});
                }
                else if (col1[v] != col && col2[v] == -1)
                {
                    col2[v] = col;
                    q.push({v, col});
                }
            }
        }
        step++;
    }

    cout << -1 << endl;
    return 0;
}
```
