# AtCoder 训练进度

更新于 2026-12-23。本文件仅保留**已接触题号索引**、**最近 2–3 周详录**与**当前待续断点**；更早记录见 [ARCHIVE.md](ARCHIVE.md)。

> 状态标签：`[已AC]` 线上判题确认 · `[本地通过-待交]` 本地样例/边界通过 · `[训练中]` 进行中 · `[待重做]` 看题解/重提示/有待修缺陷 · `[仅存档]` 本地有代码或笔记，独立程度与判题待核实

## 已接触题号索引（避重速查）

> 选题时以 `ABC 场次 + 题号` 核对下表并复查本地目录；括号内标注的仅模板/空文件**不计为已做**。

- **日常训练（`daily/`）**：
  - `ABC307`: E · `ABC310`: E · `ABC323`: D · `ABC331`: E · `ABC341`: D, E · `ABC344`: D · `ABC346`: D, E
  - `ABC351`: D · `ABC360`: D · `ABC364`: D · `ABC365`: D · `ABC367`: D · `ABC371`: E · `ABC375`: D · `ABC381`: D · `ABC389`: E · `ABC432`: E
- **比赛与专题目录（`contest/`）**：
  - `ABC146`: C · `ABC328`: A–E · `ABC345`: A–D · `ABC347`: B · `ABC456`: A–C, D（草稿） · `ABC457`: A–B
  - `ABC475`: A–D · `ABC476`: A–E · `ABC477`: A–D · `ABC478`: A–E · `ABC479`: A–D（E 已讲解待写） · `ABC480`: A–D
  - `ABC481`: A–D · `ABC482`: A–D · `ABC483`: A–D · `ABC484`: A–D · `ABC485`: A–E · `ABC486`: A–E · `ABC487`: A–E · `ABC488`: A–E · `ABC489`: A–E
- **仅模板/空文件（未作答，可继续选用）**：`ABC455` A–E、`ABC456` E、`ABC457` C、`ABC476` Chebyshev-Cafe、`ABC479` E（源码为空）、`ABC483` E。

## 本周（2026-12-21 至 12-27）

| 日期 | 题目或安排 | 状态 | 进度与要点 |
| --- | --- | --- | --- |
| 12-21（周一） | [ABC489 E](https://atcoder.jp/contests/abc489/tasks/abc489_e) | `[已AC]` | 经逐步引导与对照官方标程，用闭区间 `[s, s+l-1]`（已发 `a`）与 `[s+l, s+m-1]`（还需 `b`）排序 + 双指针 + 值域 BIT（`2*m`）在线上 AC；期间修正了 `int add` 无返回值、角色/注释颠倒、`sum(j-1)` 误传下标及 `add`/`sum` 上限不一致（`2*m` vs `3*m`）。[e.cpp](../contest/489/e.cpp) |
| 12-22（周二） | [ABC432 E · Clamp](https://atcoder.jp/contests/abc432/tasks/abc432_e) | `[已AC]` | 独立想到用双树状数组（`cnt` + `sum`）拆三段并特判 `l >= r`，且 `add`/`get_sum` 上限一致；经提示修正 `0` 值 `+1` 偏置（下标平移 `v+1`、`sum` 存原值 `v`、右界 `r+1` 及读入循环漏改）、`op == 1` 漏 `a[x] = y`、以及 `sum[N]`/`cnt[N]` 与 `i <= N` 越界（改为 `sum[N+10]`/`cnt[N+10]`）。12-22 确认线上已 AC；随后完成 4 道开放式 BIT 细节手推题（偏置闭区间、数组容量、上限不一致手推 `tr[16]`、漏 `a[x]=y` 全对，已理清 `get_sum(0)` 执行 `0` 次返回 `0`）。[22.cpp](../daily/2026/December/22.cpp) |
| 12-23（周三） | [ABC364 D · K-th Nearest](https://atcoder.jp/contests/abc364/tasks/abc364_d) | `[已AC]` | 开场不看代码通过昨日 ABC432 E 两道复盘题（`+1` 偏置三段下标与 `op == 1` 同步更新 `a[x] = y` 全对）。新题独立提出二分距离 + 排序后 `lower_bound`/`upper_bound` 统计 `[b-mid, b+mid]` 内点数，一次写对左中点与 `check >= k` 缩右界 `r = mid`，并独立通过平台区间不变量自检；经提醒加 `#define endl '\n'` 后线上 AC。[23.cpp](../daily/2026/December/23.cpp) |

## 上周（2026-12-14 至 12-20）

| 日期 | 题目或安排 | 状态 | 进度与要点 |
| --- | --- | --- | --- |
| 12-14 至 12-16 | 日练 | — | 日练目录无这三天源码记录，待补或跳过。 |
| 12-17（周四） | [ABC389 E · Square Price](https://atcoder.jp/contests/abc389/tasks/abc389_e) | `[已AC]` | 已有完整实现：二分单价上限，每类买 `(mid+p[i])/(2*p[i])` 件，用 `__int128` 判预算并用余额按 `l+1` 补买。12-19 确认线上已 AC；复盘时抽查余额补买正确性。[17.cpp](../daily/2026/December/17.cpp) |
| 12-18（周五） | [ABC365 D · AtCoder Janken 3](https://atcoder.jp/contests/abc365/tasks/abc365_d) | `[已AC]` | 独立想到按第 `i` 局高桥手势做 `O(N)` 线性 DP；引导下修正二维空 `vector` 越界、`char` 存计数溢出、`solve(int)` 误查字符 `map`、漏拆不相等两类方向（`RPPR` 反例）及 `str[i]`/`str[i-1]` 笔误（`RPPS` 反例），用分 3 类写法已在线上 AC。本地 [18.cpp](../daily/2026/December/18.cpp) 已补完「`-1e9` + 其余两格 `max`」的 `SOLVE()` 统一版并确认 AC。 |
| 12-19（周六） | [ABC371 E · I Hate Sigma Problems](https://atcoder.jp/contests/abc371/tasks/abc371_e) | `[已AC]` | 周六正赛改期至周日，自由补练 ABC E。独立提出维护 `sum[i] = sum_{r>=i} f(i, r)` 及左端点右移增量，并想到存出现位置 + `lower_bound`；引导下确认一般转移找 `A[i-1]` 的下一位置 `pos`（无则 `n+1`）、合并分支，并修正 `solve()` 中误写 `pos[a[i]]` 及漏加引用 `&`（防 `vector` 拷贝退化 `O(N^2)`）。12-19 确认线上已 AC。[19.cpp](../daily/2026/December/19.cpp) |
| 12-20（周日） | ABC489 正赛（改期） | `[已AC]` | A–D 本地已有 `a.cpp`–`d.cpp` 源码，12-21 确认 A–D 均已线上 AC（E 于 12-21 补题 AC）。[d.cpp](../contest/489/d.cpp) |

## 更早一周（2026-12-07 至 12-13）

| 日期 | 题目或安排 | 状态 | 进度与要点 |
| --- | --- | --- | --- |
| 12-07（周一） | [ABC487 E · D//v//sible](https://atcoder.jp/contests/abc487/tasks/abc487_e) | `[已AC]` | 续练周六 E 题。引导下从最小整除位数与周期删除推到二分计数，曾卡在计数相等时为何继续左移；写出求最小整除位数函数并主动推公式。存档用 `K-1` 处理分组边界，12-19 确认线上已 AC。[e.cpp](../contest/487/e.cpp) |
| 12-08（周二） | [ABC310 E · NAND repeatedly](https://atcoder.jp/contests/abc310/tasks/abc310_e) | `[已AC]` | 独立想到 `O(N^2)` 枚举；引导下按右端点与 NAND 结果分组计数，随后独立写出两种转移和单字符贡献。存档版已统一下标并输出累加结果；12-19 确认线上已 AC（复盘时再说明每个子串为何恰好计一次）。[8.cpp](../daily/2026/December/8.cpp) |
| 12-09（周三） | [ABC367 D · Pedometer](https://atcoder.jp/contests/abc367/tasks/abc367_d) | `[已AC]` | 自评记录从想 DP 转为前缀和同余；代码破环成链并滑窗统计余数（排除原地与绕整圈）。12-19 确认线上已 AC。[9.cpp](../daily/2026/December/9.cpp) |
| 12-10（周四） | [ABC341 E · Alternating String](https://atcoder.jp/contests/abc341/tasks/abc341_e) | `[已AC]` | 独立想到暴力与极大交替段；引导下改用 `set` 维护相邻相等对左下标，翻转只改 `L-1` 与 `R`。已修正右边界、改用成员函数 `lower_bound` 并判 `end()`；12-19 确认线上已 AC。[10.cpp](../daily/2026/December/10.cpp) |
| 12-11（周五） | [ABC341 D · Only one of two](https://atcoder.jp/contests/abc341/tasks/abc341_d) | `[已AC]` | 独立提出二分答案与容斥计数公式；修正整除括号 `2*(x/LCM)`、等号分支与左中点（源码注释写 12-10，按实际训练 12-11 记）。12-19 确认线上已 AC。[11.cpp](../daily/2026/December/11.cpp) |
| 12-11（周五） | [ABC146 C · Buy an Integer](https://atcoder.jp/contests/abc146/tasks/abc146_c) | `[已AC]` | 二分对照练习。本地已有修订版源码（区间 `[0, 10^9]`、右中点、`f(mid) > x` 缩右界否则保 `l = mid`），12-19 确认线上已 AC。[c.cpp](../contest/146/c.cpp) |
| 12-12（周六） | [ABC488 正赛](https://atcoder.jp/contests/abc488) | `[已AC]` | A–E 均有源码与题解笔记，12-19 确认已通过（赛中独立完成情况待按需复盘）。[比赛笔记](../contest/488/atcoder488.md) |
| 12-13（周日） | [ABC488 E · High Average Segments](https://atcoder.jp/contests/abc488/tasks/abc488_e) | `[已AC]` | 讨论了平均值取整与批量计数；12-19 补上 `q[0] = 0;` 并确认线上已 AC（见下方复盘要点）。 |

## 当前待续断点

### 待完成复盘：ABC489 E 三问（原定 12-22 开场）

- **不看代码口头回答 3 件事**：① 闭区间 `a = [s, s+l-1]`（已发）、`b = [s+l, s+m-1]`（还需）为何不用复制 `+m` 也不除 2；② `add(a[j].second, 1)` 在普通数组 `cnt[]` 视角下的含义与 `sum(2*m) - sum(br-1)`；③ 为什么 `add` 上限和 `sum` 上限必须一致（反例 `m=6` 时 `2*m=12` vs `3*m=18` 漏读 `tr[16]`）。
- **下次训练安排（12-24 周四）**：1 道 ABC E 新题（学生希望换换口味，**避开二分**）；开场可先顺手过上述 3 问（或周日集中复盘）。

### ABC488 E（已 AC，保留复盘要点）

- **已掌握**：自己想到用前缀和在 `O(1)` 求单区间平均值；经讲解理解固定阈值 `t` 后令 `q[i] = pre[i] - t*i`，把平均值严格小于 `t` 改写为 `q[r] < q[l-1]`（统计 `q[0..n]` 严格逆序对，二分使计数 `< K` 的最大整数 `t`）。
- **源码现状（12-19 核对）**：[e.cpp](../contest/488/e.cpp) 已补上 `q.resize(n + 1, 0)` 和 `cnt(mid)` 内的 `q[0] = 0;`，并确认线上已 AC。对比参考见 [比赛笔记](../contest/488/atcoder488.md)。
- **复盘备忘**：归并计数里靠 **`q[i] <= q[j]`** 放行相等元素（保证 `a = [1, 2, 3], t = 2` 时区间 `[2]` 平均值等于 `2` 不被计入严格逆序对）。

### 12 月 11 日二分对照要点（毕业后移入归档）

- **ABC341 D（找首个达到计数阈值）**：`f(mid) == K` 说明答案 `<= mid` → 保留 `r = mid`，取左中点；例 `N=2, M=3, K=3` 时 `f(4..7)` 均为 3。注意 `2 * (x / LCM)` 括号不可省略。
- **ABC146 C（找最大可行值）**：`cost(mid) == X` 说明最大可行值 `>= mid` → 保留 `l = mid`，取右中点；区间取 `[0, 10^9]`（`0` 覆盖无解）。
- **通用自检**：先写等号语义 → 选保留端与中点 → 用「两点区间」查不死循环 → 用「平台区间」查不丢解。

---

更早周次（2026-11-23 至 12-06）及历史比赛（ABC475–485）详录见 [ARCHIVE.md](ARCHIVE.md)。
