# Exercise 28 explained

**Loop order.** A matrix is one flat vector in row-major order, so the numbers of one row sit side by side in memory. The CPU
does not fetch one number at a time: it fetches a whole **cache line** (64 bytes, eight doubles) and keeps it close.
Walking along a row uses all eight doubles of each line. Walking **down** a column jumps `m` doubles each step, so almost every
step needs a new line from slow memory.

The classic `i-j-k` order reads `b[p * m + j]` with `p` changing fastest: it walks down a column of `b`. The `i-k-j` order
makes `j` the fastest loop, so `b` and `c` are both read along rows. The answer is the same, because each `c[i][j]` still gets
the same products added, but the memory pattern is far friendlier, and `aip` is read only once per row.

**row_range.** To share `rows` between `parts` threads, thread `p` takes `p * rows / parts` up to `(p + 1) * rows / parts`.
The ranges touch with no gap and no overlap, and the last one ends exactly at `rows`, even when it does not divide evenly
(10 rows between 4 threads gives 2, 3, 2 and 3 rows). Each thread writes only its own rows of `c`, so there is no data race and
no mutex is needed.

**elapsed_ms.** Use `steady_clock`, which never jumps backwards, not `system_clock`, which can be changed by the user or by time
sync. Time the thing you care about, many times, and never with another program busy: a single timing is a hint, not a fact.
