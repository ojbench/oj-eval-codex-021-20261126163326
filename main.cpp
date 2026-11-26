#include <algorithm>
#include <cstdio>
#include <utility>
#include <vector>

struct Point {
    int x;
    int y;
};

class RectangleCounter {
    std::vector<Point> points_, merged_, stack_;
    std::vector<int> lower_;

    long long count(int begin, int end) {
        if (end - begin <= 1) return 0;
        const int middle = (begin + end) / 2;
        long long answer = count(begin, middle) + count(middle, end);

        // For each right endpoint, find the highest lower point to its left
        // within the right half. A valid left endpoint must lie above it.
        stack_.clear();
        for (int i = end - 1; i >= middle; --i) {
            const Point p = points_[i];
            lower_[p.x] = -1;
            while (!stack_.empty() && stack_.back().x > p.x) {
                lower_[stack_.back().x] = p.y;
                stack_.pop_back();
            }
            stack_.push_back(p);
        }

        // In increasing y order, the stack contains exactly the left points
        // not blocked by a higher point to their right in the left half.
        stack_.clear();
        int left = begin, right = middle, output = begin;
        while (left < middle || right < end) {
            if (right == end ||
                (left < middle && points_[left].y < points_[right].y)) {
                const Point p = points_[left++];
                while (!stack_.empty() && stack_.back().x < p.x) {
                    stack_.pop_back();
                }
                stack_.push_back(p);
                merged_[output++] = p;
            } else {
                const Point p = points_[right++];
                const auto first = std::upper_bound(
                    stack_.begin(), stack_.end(), lower_[p.x],
                    [](int y, const Point& candidate) { return y < candidate.y; });
                answer += stack_.end() - first;
                merged_[output++] = p;
            }
        }
        std::copy(merged_.begin() + begin, merged_.begin() + end,
                  points_.begin() + begin);
        return answer;
    }

public:
    explicit RectangleCounter(std::vector<Point> points)
        : points_(std::move(points)), merged_(points_.size()),
          lower_(points_.size()) {
        std::sort(points_.begin(), points_.end(),
                  [](const Point& a, const Point& b) { return a.x < b.x; });
        for (int i = 0; i < static_cast<int>(points_.size()); ++i) points_[i].x = i;
        stack_.reserve(points_.size());
    }

    long long solve() { return count(0, static_cast<int>(points_.size())); }
};

int main() {
    int n;
    if (std::scanf("%d", &n) != 1) return 0;
    std::vector<Point> points(n);
    for (Point& p : points) {
        if (std::scanf("%d%d", &p.x, &p.y) != 2) return 0;
    }
    RectangleCounter counter(std::move(points));
    std::printf("%lld\n", counter.solve());
}
