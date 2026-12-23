// https://atcoder.jp/contests/abc310/tasks/abc310_e
// ABC310 E — NAND repeatedly
// 2026.12.8
#include <bits/stdc++.h>

using namespace std;
#define ll long long
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    string str;
    cin >> str;
    str = " " + str;
    vector<vector<int>> dp(n + 1, vector<int>(2, 0));

    ll ans = 0;
    for (int i = 1; i <= n; i++)
    {
        if (str[i] == '0')
        {
            dp[i][1] = dp[i - 1][0] + dp[i - 1][1];
            dp[i][0] = 1;
        }
        if (str[i] == '1')
        {
            dp[i][1] = dp[i - 1][0] + 1;
            dp[i][0] = dp[i - 1][1];
        }
        ans += dp[i][1];
    }
    cout << ans << endl;

    return 0;
}

/*
 307_e + 310_e
反思：
今天这道题目我自己想到了n*n的做法，也就是我们正常暴力做法。每次对于我们的f全部保存，
但是实际上我们认真观察发现（我们最后的结果之和我们的每一步f的结果有关），而且f的结果只有0和1两种情况
到这里其实就很明显需要dp来做了
NAND（0，0）= 1 NAND （0，1） = 1，NAND（1，0） =1
NAND（1，1）= 0

我们先用 dp[……] 表示扫到第 i 位时，与子串贡献有关的信息。为了确定具体要维护什么，先看暴力枚举中一个子串是怎么向右延长的。

把以第 i-1 位结尾的子串 S[l..i-1] 接上第 i 位字符Si，得到

f(l,i)=NAND(f(l,i-1),Si).

同一轮里，这些子串接上的都是 Si。因此，只要两个旧子串的结果相同，它们延长后的结果也相同。
旧结果只有 0 和 1 两种，所以我们可以按结果把旧子串分成两组。转移时，每组算一次 NAND，再把整组的数量加到对应的新组。

于是定义 dp[i][v] 表示以第 i 位结尾、NAND 结果为 v 的子串个数。第二维 v 是分组的依据，数组里存的是这一组的数量。

每轮更新完两组后，再把新出现的单字符子串 Si 加入对应的一组。本轮对答案的贡献就是 dp[i][1]。
这样只需按右端点扫描一遍，每轮处理两组计数，时间复杂度从 (O(N^2)) 降为 (O(N))。


*/
