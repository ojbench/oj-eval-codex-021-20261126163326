# Rectangle counting

Sort points by x and replace x coordinates with their ranks. Recursively
divide this order into two halves. Count pairs wholly inside either half
recursively, then count pairs whose bottom-left point is in the left half
and whose top-right point is in the right half. Each recursive call returns
its points sorted by y, allowing a linear merge.

For a right endpoint q, let lower[q] be the largest y coordinate of a point
in the right half with both x < q.x and y < q.y, or -1 if none exists.
A left endpoint p avoids every right-half blocker exactly when
p.y > lower[q]. Compute these thresholds by scanning the right half in
decreasing y order. Maintain a stack of points with increasing x; when a
new point has smaller x than a stack suffix, it supplies the first (and
thus highest) lower-y blocker for those popped points.

Next scan both halves in increasing y order. Maintain a stack of left
points with decreasing x. When a new left point arrives, remove the suffix
with smaller x: the new point blocks every removed point from pairing with
any future right endpoint. All remaining points have no left-half blocker.
The stack is also increasing in y because points arrive in that order.
At a right endpoint q, binary search this stack for the suffix with
y > lower[q]. Every point in that suffix forms one valid rectangle with q:
its y is smaller than q.y, and neither half contains a blocker. Conversely,
every valid crossing pair satisfies both conditions and is counted.

Each pair belongs to exactly one recursive split, so the sum is the answer.
Distinct x and y coordinates mean no additional boundary cases are needed.

Each merge takes O(m log m) time on m points. Total time is O(n log^2 n),
with O(n) storage shared by all recursive calls and O(log n) call depth.
The answer uses a 64-bit integer because it can exceed 32-bit capacity.

## Local validation

Build with `cmake . && make`, then run `python3 tests/check.py`.
The test script checks every permutation of sizes 2 through 7, 500 seeded
random cases against brute force, and maximum-size increasing, decreasing,
two decreasing blocks, and random inputs. The two-block case has
10,000,000,000 valid rectangles and checks both performance and overflow.
The sample-data directory mentioned in README.md was not available.
