**篱莘龙是乃龙。**
# Ynoi 题目乱解
题目按题号排列。如果出现未经声明使用的变量，说明作者认为做过 Ynoi 的都应该理解变量含义。
## P3934
### 题意
$$
\begin{aligned}
\textbf{Modify:}\quad&A_{[l,r]}\mathrel{+}=x\\
\textbf{Query:}\quad&A_l^{A_{l+1}^{\dots^{A_r}}}\bmod p\\
\textbf{Data Range:}\quad&l,r,n,m\sim5\times10^5,\quad A_i,x\sim2\times10^9,\quad p\sim2\times10^7
\end{aligned}
$$
### 解法
考虑用扩展欧拉定理：$a^{n\bmod\varphi(p)+\varphi(p)}\equiv a^n\pmod p$，前提是 $n\ge\varphi(p)$。
- **Modify**：线段树上的区间加操作。
- **Query**：从左向右压栈操作数，如果 $A_i<\varphi(p)$ 就不动 $p$。
由于 $2\nmid p\implies2\mid\varphi(p)$ 且 $2\mid p\implies \varphi(p)\le\frac p2$，因此 $p$ 只降 $O(\log p)$ 次 $p$ 就降到 $1$，此时直接弹栈累记即可。
同时如果途中遇到 $1$ 也直接结束就好。
### 优化与卡常
- **差分优化**：同步维护一个差分数组，每次只有 $l$ 的值从树状数组中取，后面的 $A_i$ 都可以 $O(1)$ 递推。
- **编译期优化**：编译期可计算 $\le\sqrt V$ 的质数（$607$ 个）和 $i\le12500$ 的 $\varphi(i)$。
- **快速幂优化**：不用复杂的特判，只返回原值（如果不用取模），或者返回取模后的值加模数。
这样统一扩展欧拉定理的两种情况。
- **Barrett 约减优化**：对 `qpow` 做一次 Barrett 约减除法，之后每次仅需乘法和移位。
### Tag（截至提交）
时间最优解。
1. **467ms/12.27MB/4.29KB**
2. **579ms/8.49MB/3.74KB**
3. 1.66s/118.48MB/9.28KB
空间最优解。
1. **579ms/8.49MB/3.74KB**
2. **467ms/12.27MB/4.29KB**
3. 2.05s/14.93MB/1.71KB
---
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
- **Modify**：整块打区间加标记，散块暴力加。
散块修改后，所在块对应数组重新 `sort`；整块加不影响相对顺序，无需重构。
单次复杂度 $O(B\log B+\frac nB)$。
- **Query**：二分答案。每个块二分出小于等于当前答案的数的数量，加上散块的数量，以此决定二分方向。
单次复杂度 $O(\log V(\frac nB\log B+B))$。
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
- **Modify**：先在 $x$ 的 `vector` 中二分查找 $l$，然后遍历直到下标超过 $r$。
每个 `vector` 附带一个并查集，初始时指向后一项，类似链表。
若遍历到一个下标发现它并非 $x$ 的倍数，则之后都不可能是，将其并入后一个下标，以避免持续访问过时元素。
- **Query**：另开一个树状数组同步更新。区间和为 $\sum A_{[1,r]}-\sum A_{[1,l)}$。
### 优化与卡常
- **并查集优化**：跳过连续非法元素，将它们的父亲直接指向下一个合法元素，实现路径压缩。
- **树状数组优化**：支持 $O(n)$ 建树，核心是节点 $i$ 的初始值为 $(i-\operatorname{lowbit}(i),i]$ 的区间和。
- **内存分配优化**：先统计每个因子在 $A$ 中的出现次数（枚举 $A_i$ 而非因子），将总容量拼成连续数组，用 `hd[i]` 记录起始偏移，第二次遍历再填入具体下标，避免动态分配。
- **编译期优化**：`SPF` 数组可编译期计算，但需要限制计算次数（例如只计算奇数）。
### Tag（截至提交）
时间最优解。
1. **2.02s/156.54MB/4.64KB**
2. 2.13s/22.78MB/3.01KB
3. 2.16s/23.64MB/2.95KB
