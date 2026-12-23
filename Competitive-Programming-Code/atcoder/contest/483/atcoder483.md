# AtCoder Beginner Contest 483

题目链接：[AtCoder Beginner Contest 483](https://atcoder.jp/contests/abc483/tasks)

### **A - Double-Sided Printing**

题意：我们要打印一份有N页的资料，每张纸的正反两面都可以各打印一页，问最少需要多少张纸。

思路：一张纸可以打印两页，所以直接把N除以2向上取整就行。如果N是奇数，最后剩下的一页也需要一张纸，代码中用 `(n + 1) / 2` 就可以把这两种情况一起处理。

时间复杂度和空间复杂度均为 `O(1)`。

```c++
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define endl '\n'
#define pair <int, int> pii;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;

    cout << (n + 1) / 2 << endl;
    return 0;
}
```

### **B - Flip Card Stack**

题意：有N张卡片，从上到下按照 `1, 2, ..., N` 的顺序叠在一起，最开始全部正面朝上。接下来进行Q次操作，每次把最上面的K张卡片作为一整叠翻过来，再放回原处。问所有操作结束后，卡片的顺序和正反面分别是什么。输出时，正面朝上的卡片输出它的编号，反面朝上的卡片输出编号的相反数，每张卡片各占一行。

思路：这个题直接按照题意模拟就可以了，不过需要注意，**把一整叠卡片翻过来，既会改变卡片顺序，也会改变每张卡片的正反面。**

我们用数组a保存从上到下的卡片状态，绝对值表示编号，正负号表示正反面。每次操作时，先把前K个数全部取相反数，再用 `reverse` 把前K个数的顺序反转，这样就完成了一次翻转。

例如最开始是 `[1, 2, 3, 4, 5]`，翻转最上面的3张后就变成 `[-3, -2, -1, 4, 5]`。如果一张原本反面朝上的卡片再次被翻转，它的负号也会被取反，重新变成正面朝上。

因为N和Q最多都只有100，每次直接遍历并反转完全可以通过。时间复杂度为 `O(NQ)`，空间复杂度为 `O(N)`。

```c++
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define endl '\n'
#define pair <int, int> pii;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, q;
    cin >> n >> q;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++)
        a[i] = i;

    for (int i = 0; i < q; i++)
    {
        int x;
        cin >> x;
        for (int j = 1; j <= x; j++)
            a[j] = -a[j];
        reverse(a.begin() + 1, a.begin() + x + 1);
    }

    for (int i = 1; i <= n; i++)
        cout << a[i] << endl;

    return 0;
}
```

### **C - Second Choice Election**

题意：AtCoder村要选举村长，有N名候选人和M名投票者。每名投票者都有第一选择 `A[i]` 和第二选择 `B[i]`，并且这两个候选人不同。如果第一选择没有退选，就把票投给第一选择；如果第一选择退选，就改投第二选择。现在分别考虑每一名候选人单独退选的情况，输出剩下的候选人中谁会当选。得票最多的人当选，票数相同时选择编号最小的人。

思路：如果每次都重新统计所有人的选票，就需要 `O(NM)` 的时间，而N和M都可以达到 `2 × 10^5`，这样肯定不行。我们需要先想清楚，**一个人退选后，到底有哪些选票会发生变化？**

只有第一选择是这个人的选票需要转移，其余选票都不受影响。因此，我们先用 `sum[i]` 统计第一选择为i的票数，再用 `cnt[i]` 保存这些投票者的第二选择。这样候选人i退选时，只需要遍历 `cnt[i]`，给里面记录的候选人分别加一票。

但是转移完选票后，如果还要遍历所有候选人找最大值，复杂度依然会变成 `O(N^2)`。这里我们可以提前记录原始票数排名前两位的候选人，也就是代码中的 `ans.first` 和 `ans.second`。票数相同时，编号较小的人排在前面。

处理候选人i退选时，如果原来的第一名就是i，就用第二名作为当前答案；否则直接用第一名。接下来，每转移一张选票，就拿获得这张票的人和当前答案比较，票数更多就更新，票数相同则比较编号。**没有获得转移选票的人，票数没有变化，所以不用重新检查。**

注意 `cnt[i]` 中可能出现重复编号，这表示有多名投票者选择了同一个第二选择，每一项都对应一张真实的选票，不能去重。例如三张选票分别是 `(1, 3)、(1, 3)、(2, 3)`，候选人1退选时，两张票都会转给候选人3，最后3获得2票、2获得1票，因此3当选。

每次输出答案后，还要把刚才转移的票减回去，因为每一行都独立考虑“只有当前候选人退选”的情况。所有 `cnt[i]` 的长度之和就是M，每张选票只会被转移和撤销各一次，因此总时间复杂度为 `O(N + M)`，空间复杂度为 `O(N + M)`。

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

    vector<vector<int>> cnt(n + 1);
    vector<int> sum(n + 1);
    for (int i = 1; i <= m; i++)
    {
        int a, b;
        cin >> a >> b;
        cnt[a].push_back(b);
        sum[a]++;
    }

    pair<int, int> ans = {-1, -1};
    for (int i = 1; i <= n; i++)
    {
        if (ans.first == -1 || sum[i] > sum[ans.first])
        {
            ans.second = ans.first;
            ans.first = i;
        }
        else if (ans.second == -1 || sum[i] > sum[ans.second])
            ans.second = i;
    }
    for (int i = 1; i <= n; i++)
    {
        int res = -1;
        if (ans.first == i)
            res = ans.second;
        else
            res = ans.first;

        for (int j = 0; j < cnt[i].size(); j++)
        {
            sum[cnt[i][j]]++;
            if (sum[cnt[i][j]] > sum[res] || (sum[cnt[i][j]] == sum[res] && cnt[i][j] < res))
                res = cnt[i][j];
        }
        cout << res << endl;
        for (auto x : cnt[i])
            sum[x]--;
    }
    return 0;
}
```

### **D - Glitchy Robot**

题意：数轴上有一个机器人，最开始位于坐标0。给定一个长度为N的整数序列A，第i次移动时，机器人会从当前坐标x连续移动到 `x + A[i]`。我们可以在启动机器人之前，选择至多一个数，把它改成相反数，也可以不修改。问最优情况下，机器人一共能经过多少个不同的整数坐标，起点和移动途中经过的坐标都要计算。

思路：这个题首先要注意，机器人是**连续移动**的。例如从0移动到3，不只是经过0和3，还会经过中间的1和2。所以我们不用去记录每个整数坐标，只需要知道机器人到达过的最左端和最右端。

如果最左端是l、最右端是r，因为移动轨迹在数轴上是连续的，中间的整数一定全部经过，答案就是 `r - l + 1`。而每次移动都是沿直线走，极值一定出现在起点或者某次移动的终点，不会在途中出现新的极值。

我们用 `qa[i]` 记录A的前i项之和，那么它就是机器人完成第i次移动后的坐标，另外 `qa[0] = 0` 表示起点。问题就变成了：修改一个数的符号后，怎样快速求出这些坐标中的最大值和最小值？

假设我们把 `a[i]` 改成 `-a[i]`，第i次移动之前的位置完全不变；从第i次移动开始，所有终点都会比原来减少 `2 * a[i]`。因为原来加的是 `a[i]`，现在加的是 `-a[i]`，两者相差的就是 `-2 * a[i]`。

因此，枚举修改位置i时，我们可以把所有终点坐标分成两段：`qa[0..i-1]` 保持不变，`qa[i..n]` 整体平移 `-2 * a[i]`。为了快速找到这两段的极值，提前处理四个数组：

- `smx[i]`、`smn[i]`：`qa[0..i]` 中的最大值和最小值。
- `emx[i]`、`emn[i]`：`qa[i..n]` 中的最大值和最小值。

这样，把 `a[i]` 变号后，最左端和最右端就分别是：

$$
l=\min\bigl(smn[i-1],\ emn[i]-2a[i]\bigr)
$$

$$
r=\max\bigl(smx[i-1],\ emx[i]-2a[i]\bigr)
$$

再用 `r - l + 1` 更新答案就可以了。注意分界点：第i次移动的终点已经受到了修改影响，所以前一段到 `i-1` 为止，后一段从i开始。另外题目允许不修改，我们先用原来的最大坐标减最小坐标加一初始化答案，再枚举所有修改位置。

例如 `A = [-2, 3, -2]`，原来的路径是 `0 → -2 → 1 → -1`，一共经过 `[-2, 1]` 中的4个整数坐标。如果把第二项3改成-3，路径就变成 `0 → -2 → -5 → -7`，一共经过 `[-7, 0]` 中的8个整数坐标。

预处理和枚举修改位置都是 `O(N)`，总时间复杂度为 `O(N)`，空间复杂度为 `O(N)`。这里N可以达到 `2 × 10^5`，每一步的移动距离可以达到 `10^9`，所以坐标、前缀和以及答案都需要使用 `long long`。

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
    vector<ll> a(n + 1), qa(n + 1, 0);
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
        qa[i] = qa[i - 1] + a[i];
    }
    vector<ll> smx(n + 1), smn(n + 1);
    vector<ll> emx(n + 1), emn(n + 1);

    for (int i = 1; i <= n; i++)
    {
        smx[i] = max(smx[i - 1], qa[i]);
        smn[i] = min(smn[i - 1], qa[i]);
    }

    emx[n] = emn[n] = qa[n];
    for (int i = n - 1; i >= 0; i--)
    {
        emx[i] = max(emx[i + 1], qa[i]);
        emn[i] = min(emn[i + 1], qa[i]);
    }

    ll ans = smx[n] - smn[n] + 1;
    for (int i = 1; i <= n; i++)
    {
        ll l = min(smn[i - 1], emn[i] - 2 * a[i]);
        ll r = max(smx[i - 1], emx[i] - 2 * a[i]);
        ans = max(ans, r - l + 1);
    }

    cout << ans << endl;
    return 0;
}
```
