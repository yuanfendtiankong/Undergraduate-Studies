# AtCoder 训练历史归档

本文件保存从 [PROGRESS.md](PROGRESS.md) 滚动归档的早期周次详录与历史比赛复盘。避重请统一以 `PROGRESS.md` 顶部的「已接触题号索引」为准。

## 2026-11-30 至 12-06

| 日期 | 题目或安排 | 状态 | 进度与要点 |
| --- | --- | --- | --- |
| 11-30（周一） | [ABC344 D · String Bags](https://atcoder.jp/contests/abc344/tasks/abc344_d) | `[仅存档]` | `dp[i][j]` 记录前 `i` 个袋子拼出目标串前 `j` 个字符的最少花费，跳过或匹配当前袋子中一个串，均从上一层转移。[30.cpp](../daily/2026/November/30.cpp) |
| 12-01（周二） | [ABC307 E · Distinct Adjacent](https://atcoder.jp/contests/abc307/tasks/abc307_e) | `[仅存档]` | 用「首项与当前末项相同 / 不同」两状态计数，取首尾不同状态处理环形相邻约束。[1.cpp](../daily/2026/December/1.cpp) |
| 12-02（周三） | [ABC351 D · Grid and Magnet](https://atcoder.jp/contests/abc351/tasks/abc351_d) | `[仅存档]` | 有 BFS 和递归 DFS 两版。可移动格按连通块全局去重，靠磁铁格在单块内去重后清标记；大网格优先 BFS（DFS 有栈深风险）。两文件注释写 12-01，实际训练日期待确认。[BFS](../daily/2026/December/2_bfs.cpp) · [DFS](../daily/2026/December/2_dfs.cpp) |
| 12-03（周四） | [ABC331 E · Set Meal](https://atcoder.jp/contests/abc331/tasks/abc331_e) | `[仅存档]` | 配菜按价格降序，每道主菜取首个未被禁配的配菜。每次跳过对应一组禁配，总查询次数至多 `N + L`。[3.cpp](../daily/2026/December/3.cpp) |
| 12-04（周五） | [ABC381 D · 1122 Substring](https://atcoder.jp/contests/abc381/tasks/abc381_d) | `[本地通过-待交]` | 滑窗修订版本地通过 5 个用例，详录见下文。[4.cpp](../daily/2026/December/4.cpp) |
| 12-05（周六） | [ABC487 正赛](https://atcoder.jp/contests/abc487) | `[仅存档]` | 本地存有 A–E 代码与题解，同日讨论了 E 题；赛中完成情况与判题待确认。[比赛笔记](../contest/487/atcoder487.md) |
| 12-06（周日） | 周日复盘 | — | 当日复盘记录缺失；ABC487 E 续练记于 12-07。 |

### ABC381 D 的修订与验证

- 从暴力枚举过渡到滑窗，在引导下写出奇偶两趟、逐对扫描。旧稿先把当前位置写入 `cnt` 再查询导致 `l` 跳到 `j + 2`，且漏了输出；修订版改为先查旧位置、用 `max` 推进 `l`，再写入当前 `j` 并输出 `ans`。[4.cpp](../daily/2026/December/4.cpp)
- 配对不等时 `l = j + 2`（本轮长度为 0）。断点前旧位置 `+ 2` 不会超过重置后的 `l`，故同一趟可保留旧记录、两趟之间清空 `map`。复杂度时间 `O(N log N)`、空间 `O(N)`。
- 本地验证：`[1] -> 0`、`[1,1,2,2] -> 4`、`[3,1,1,2,2] -> 4`、`[1,1,2,2,1,1] -> 4`、`[1,1,2,3,1,1] -> 2`。复盘要点：独立说明遇重复时为何取旧位置 `+ 2` 以及 `max` 如何防左端点后退。

## 2026-11-23 至 11-27

| 日期 | 题目 | 状态 | 存档实现与复盘要点 |
| --- | --- | --- | --- |
| 11-23（周一） | [ABC360 D · Ghost Ants](https://atcoder.jp/contests/abc360/tasks/abc360_d) | `[仅存档]` | 按方向分组排序，对向右蚂蚁起点 `x` 用两次 `upper_bound` 统计向左蚂蚁在 `(x, x + 2T]` 内的数量。[23.cpp](../daily/2026/November/23.cpp) |
| 11-24（周二） | [ABC375 D · ABA](https://atcoder.jp/contests/abc375/tasks/abc375_d) | `[仅存档]` | 入口 `solve3()` 按字母维护次数与位置和累加右端点贡献；另存的 `solve4()` 有错（`ABA` 输出 `0`，应为 `1`）。[24.cpp](../daily/2026/November/24.cpp) |
| 11-25（周三） | [ABC346 D · Gomamayo Sequence](https://atcoder.jp/contests/abc346/tasks/abc346_d) | `[仅存档]` | 预处理两种交替串的翻转费用前缀和，枚举唯一一对相等相邻位置拼接两段费用（注释写 11-26，实际训练日期待确认）。[25.cpp](../daily/2026/November/25.cpp) |
| 11-26（周四） | [ABC323 D · Merge Slimes](https://atcoder.jp/contests/abc323/tasks/abc323_d) | `[仅存档]` | 按大小的奇数部分分组，把合并转为二进制进位统计 `1` 的个数；另存按大小升序用 `map` 模拟进位版。[26.cpp](../daily/2026/November/26.cpp) |
| 11-27（周五） | [ABC346 E · Paint](https://atcoder.jp/contests/abc346/tasks/abc346_e) | `[仅存档]` | 倒序处理行列染色，每行每列只计最后一次操作，按对向剩余未覆盖数累加贡献，最后补默认色格子。[27.cpp](../daily/2026/November/27.cpp) |

## 历史比赛训练与复盘（ABC475–486）

| 题目 | 状态 | 可核对的进展 | 本地资料 |
| --- | --- | --- | --- |
| ABC475 C | `[仅存档]` | 赛中从指数 DFS 起步；赛后独立推到区间枚举与固定左端点二分，提示下推到双指针。 | [比赛笔记](../contest/475/atcoder475.md) |
| ABC476 C / D / E | `[仅存档]` | C 独立想到维护降序前三名；D 用反例否掉两种贪心后改枚举饮料数（证明需引导）；E 留有线段树区间最值与单点更新资料。 | [比赛笔记](../contest/476/atcoder476.md) |
| ABC477 D | `[仅存档]` | 贴过切换与染色草稿，卡在维护未覆盖时段；复盘含倒序集合与正序版本号两种思路。 | [比赛笔记](../contest/477/atcoder477.md) |
| ABC478 E | `[仅存档]` | 贴过 Tarjan SCC 缩点、检查分量内严格边、缩点图拓扑最长路 DP 的代码。 | [lt-and-le.cpp](../contest/478/lt-and-le.cpp) |
| ABC479 E | `[待重做]` | 讨论了 DFS 序、子树大小与差分；曾混用节点编号与 DFS 序下标、看反父子方向，已能解释子树大小关系，待独立写 DFS 预处理。 | [比赛笔记](../contest/479/atcoder479.md) |
| ABC481 D | `[仅存档]` | 独立提出 Dijkstra，随后讨论 0/1 边权与 0-1 BFS；笔记存有 Dijkstra 实现。 | [比赛笔记](../contest/481/atcoder481.md) |
| ABC484 C / D | `[待重做]` | C 独立提出第一处不同与两移动方向，卡在整段验证、端点与提前退出；D 需按不同结果数组去重。原笔记记录当时两题均未独立写出。 | [比赛笔记](../contest/484/atcoder484.md) |
| ABC485 E | `[待重做]` | 练习把末边颜色加入 BFS 状态并为每点保留两种不同末边颜色的最短到达；存档代码已补终点与不可达输出，待独立证明支配剪枝。 | [比赛笔记](../contest/485/atcoder485.md) · [e.cpp](../contest/485/e.cpp) |
| ABC486 A–E | `[仅存档]` | 本地存有 A–E 源码与题解笔记，用于避重与按需复盘。 | [比赛笔记](../contest/486/atcoder486.md) |
