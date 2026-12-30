**篱莘龙是乃龙。**
# Ynoi 题目乱解
题目按题号排列。如果出现未经声明使用的变量，说明作者认为做过 Ynoi 的都知道意思。
## P5356
### 题意
$$
\begin{aligned}
\textbf{Modify:}\quad&A_{[l,r]}\mathrel{+}=k\\
\textbf{Query:}\quad&A_{[l r]}^{(k)}\\
\textbf{Data Range:}\quad&l,r,n,m\sim10^5,\quad A_i,k\sim[-2\times10^4,2\times10^4]
\end{aligned}
$$
### 解法
考虑分块，维护每个块 `sort` 后的数组。
- **Modify**：整块打区间加标记，散块暴力加。散块修改后，所在块对应数组重新 `sort`；整块加不影响相对顺序，无需重构。单次复杂度 $O(B\log B+\frac nB)$。
- **Query**：二分答案。每个块二分出小于等于当前答案的数的数量，加上散块的数量，以此决定二分方向。单次复杂度 $O(\log V(\frac nB\log B+B))$。
### 优化与卡常
- **边界剪枝**：如果当前二分的值 $\le\min$ 或 $\ge\max$，直接返回 $0$ 或 $r-l+1$。
- **参数调优**：块大小取 $B\sim550$。
---
## P5610
### 题意
$$
\begin{aligned}
\textbf{Modify:}\quad&x\mid A_i\implies A_i\mathrel{/}=x\\
\textbf{Query:}\quad&\sum A_{[l,r]}\\
\textbf{Data Range:}\quad&l,r,n,m\sim10^5,\quad A_i\sim5\times10^5
\end{aligned}
$$
### 解法
考虑对每个因子开一个 `vector`，维护其在原数组中出现的下标。
- **预处理**：枚举每个数的所有因子，将下标插入对应 `vector` 中；使用 `SPF`（最小质因子）数组可在 $O(V\log V)$ 内完成。
- **Modify**：先在 $x$ 的 `vector` 中二分查找 $l$，然后遍历直到下标超过 $r$。每个 `vector` 附带一个并查集，初始时指向后一项，类似链表。若遍历到一个下标发现它并非 $x$ 的倍数，则之后都不可能是，将其并入后一个下标，以避免持续访问过时元素。
- **Query**：另开一个树状数组同步更新。区间和为 $\sum A_{[1,r]}-\sum A_{[1,l)}$。
### 优化与卡常
- **并查集优化**：跳过连续非法元素，将它们的父亲直接指向下一个合法元素，实现路径压缩。
- **树状数组优化**：支持 $O(n)$ 建树，核心是节点 $i$ 的初始值为 $(i-\operatorname{lowbit}(i),i]$ 的区间和。
- **内存分配优化**：先统计每个因子在 $A$ 中的出现次数（枚举 $A_i$ 而非因子），将总容量拼成连续数组，用 `hd[i]` 记录起始偏移，第二次遍历再填入具体下标，避免动态分配。
- **编译期优化**：`SPF` 数组可编译期计算，并限制计算次数（例如只计算奇数）以卡常。
