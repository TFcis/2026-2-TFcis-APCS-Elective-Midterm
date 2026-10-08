# 心跳不已

\begin{figure}[h]
\centering
\includegraphics[width=5in]{title.jpg}
\caption{鳴潮}
\end{figure}

心時常會變回狐狸姿態跑步，如圖所示。

\begin{figure}[h]
\centering
\includegraphics[width=4in]{title2.jpg}
\caption{鳴潮}
\end{figure}

這次心將 $n$ 個相同大小、高度的立足點，以相等間隔排列成一直線。起步點視為立足點 $0$，目標是跑到立足點 $n$ 停下。

心可以自由地加速減速，但速度有其上限，加速度與減速度亦有上限。

當然為了不在御者面前丟臉，心希望能將速度控制得恰到好處，抵達立足點 $n$ 最後一步的速度，必須是能夠在下一步減速至 $0$ 的速度，好讓他能優雅地停在終點，不至於跑過頭。

有天心察覺到御者會偷偷觀察他跑步，所以想在跑法上多做點變化以增加觀賞性。他開始好奇能有多少種不同的跑法能達成條件，只要踩過的立足點不完全相同，就算不同跑法。你能夠幫幫他嗎？

定義心一步從立足點 $x$ 跳到 $x+k$ 時，速度為 $k$。$k$ 必定為整數。一開始的速度為 $0$。

當目前速度為 $k$ 時，下一步的速度最低為 $\max(0, k-b)$ 最高為 $\min(s, k+a)$。但在還沒抵達立足點 $n$ 之前，速度不可中途降至 $0$。

答案可能會很大的關係，除以 $998244353$ 取其餘數回答即可。

\begin{figure}[h]
\centering
\includegraphics[width=4.5in]{title3.jpg}
\caption{鳴潮}
\end{figure}

\begin{figure}[h]
\centering
\includegraphics[width=2.5in]{title4.jpg}
\caption{鳴潮}
\end{figure}

\clearpage

## 輸入
輸入第一行給 $2$ 個正整數 $n$ 和 $s$，代表這次要跑的距離與速度上限。

第二行給 $2$ 個正整數 $a$ 和 $b$，代表加速上限和減速上限。

輸入皆為整數，同一行的整數間以一個空白分隔。

## 輸出
輸出有多少種合乎限制的跑法，除以 $998244353$ 後的餘數。

## 輸入限制
 - $1\leq n\leq 10^5$
 - $1\leq a, b\leq 500$
 - $1\leq s\leq 500$

## 子任務
\subtasks

\clearpage

## 範例輸入一
\testfile{0-01.in}

## 範例輸出一
\testfile{0-01.out}

## 範例輸入二
\testfile{0-02.in}

## 範例輸出二
\testfile{0-02.out}

## 範例輸入三
\testfile{0-03.in}

## 範例輸出三
\testfile{0-03.out}

\begin{figure}[h]
\centering
\includegraphics[width=5in]{title5.jpg}
\caption{鳴潮}
\end{figure}
