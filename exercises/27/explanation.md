# Exercise 27 explained

**Matrix multiplication**: element `(i, j)` of the product is the **row `i` of `a` times column `j` of `b`**: multiply the
pairs and add them up, which is a dot product (lesson 6). A row of `a` has `a.cols()` numbers and a column of `b` has
`b.rows()` numbers, so they can only be paired when those two are equal. That is the shape rule: `(n x k)` times
`(k x m)` gives `n x m`. A `2x3` times a `3x2` is fine and gives `2x2`. A `2x3` times a `2x3` is not, and we throw an error
that says so, instead of reading elements that do not exist.

Three loops: `i` and `j` pick the output element, and the inner `k` loop is the dot product. That is `n * m * k`
multiplications, 12 for the example `2x3` times `3x2`. Lesson 28 makes this loop fast.

**Transpose** swaps rows and columns: element `(r, c)` goes to `(c, r)`. Transposing twice gives the original back, which
makes a good test.

**add_row** adds a bias row to every row of a matrix. A layer of a neural network computes `x * w`, and then adds one
bias number per neuron, the same for each example. The `1 x cols` shape of the bias says "one number for each column".

**Another way:** `out(i, j)` could be built with `std::inner_product`, but then the column of `b` would have to be copied
out first, because a column is not contiguous in row-major storage.
