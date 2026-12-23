// https://atcoder.jp/contests/abc341/tasks/abc341_e
// E - Alternating String
// 2026.12.10

#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, q;
    cin >> n >> q;
    string str;
    cin >> str;
    str = " " + str;
    set<int> bad;
    for (int i = 1; i < n; i++)
        if (str[i] == str[i + 1])
            bad.emplace(i);

    for (int i = 1; i <= q; i++)
    {
        int op, l, r;
        cin >> op >> l >> r;
        if (op == 1)
        {
            if (l > 1)
            {
                if (bad.count(l - 1) != 0)
                    bad.erase(l - 1);
                else
                    bad.emplace(l - 1);
            }
            if (r < n)
            {
                if (bad.count(r) != 0)
                    bad.erase(r);
                else
                    bad.emplace(r);
            }
        }
        else
        {
            auto be = bad.lower_bound(l);
            if (be != bad.end() && *be + 1 <= r)
                cout << "No" << endl;
            else
                cout << "Yes" << endl;
        }
    }

    return 0;
}

/*
本题反思：
思考过程

1. 我一开始想逐个翻转字符，再用 substr 取出查询区间检查，最坏会扫 O(NQ) 个字符。
   然后想到维护每个极大的好串区间。查询时只要看 L 和 R 是否在同一段，
   但更新时我还在按翻转区间和好串的相交情况分类，想判断哪些段要拆开或合并。

2. 我起初划掉了「好串整体翻转后仍是好串」这句话，后来发现可以从相邻字符入手。
   两个字符一起翻转，或者都保持原样，它们的相等关系都不变。只有恰好翻转其中
   一个字符，才会把相等变成不等，或者反过来。这样就能解释好串为什么会在
   翻转区间两端发生拆分或合并。

3. 接下来反过来想，判断一个区间是坏串，只要找到其中一对相邻且相等的字符。
   比如 010011 整段是坏串，其中的 [1,3] 却是好串。只知道某段很长的串是坏串，
   还得问查询有没有完整包含里面的相等对。于是我把每个相等对当成一个切分位置，
   用左下标 i 表示第 i、i+1 位之间的分界。沿这些位置切开，得到的就是我原来
   想维护的极大好串区间。

4. 用 010011 验证一下。原来的分段是 010 | 01 | 1。翻转 [3,5] 后变成
   011101。第 2、3 位从不同变成相等，要切开。第 5、6 位从相等变成不同，
   可以合并。第 3、4 位一起翻转，依然相等，所以分段变成 01 | 1 | 101。

踩过的坑

- 我一开始把右边界写成 (R-1,R)，后来又以为碰到右边界就删除。真正跨过右端
  的一对是 (R,R+1)。R<N 只说明这一对存在，插入还是删除要看它原来是否相等。
- 查询 [L,R] 时，坏位置的左下标必须小于 R。i=R 代表第 R、R+1 位相等，
  查询只包含这一对的左边一个字符。
- 对 set、map、multiset、multimap 查下界时，用容器自己的 lower_bound。
  通用 lower_bound 的比较次数是对数级，但在这些容器上最坏要移动线性次数的
  迭代器。查到结果后，先确认迭代器不等于 end()，再解引用。
*/