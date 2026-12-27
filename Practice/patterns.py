"""Six short exercises. Run this file directly with Python 3."""


def range_sums(numbers, queries):
    """Each query [left, right] includes both endpoints."""
    prefix = [0]
    for number in numbers:
        prefix.append(prefix[-1] + number)
    answers = []
    for left, right in queries:
        if not 0 <= left <= right < len(numbers):
            raise IndexError("Invalid range")
        answers.append(prefix[right + 1] - prefix[left])
    return answers


def best_window(numbers, k):
    """Largest sum of exactly k consecutive entries."""
    if not 1 <= k <= len(numbers):
        raise ValueError("Invalid window size")
    total = sum(numbers[:k])
    best = total
    for i in range(k, len(numbers)):
        total += numbers[i] - numbers[i - k]  # Add one, drop one.
        best = max(best, total)
    return best


def two_sum_sorted(numbers, target):
    """Return distinct indices. Input must be sorted in ascending order."""
    left, right = 0, len(numbers) - 1
    while left < right:
        total = numbers[left] + numbers[right]
        if total == target:
            return left, right
        if total < target:
            left += 1
        else:
            right -= 1
    return None


def next_greater(numbers):
    """First strictly larger value to the right, or None."""
    answer = [None] * len(numbers)
    waiting = []  # Indices still waiting for a bigger number.
    for i, value in enumerate(numbers):
        while waiting and numbers[waiting[-1]] < value:
            answer[waiting.pop()] = value
        waiting.append(i)
    return answer


def frequencies(words):
    counts = {}
    for word in words:
        counts[word] = counts.get(word, 0) + 1
    return counts


def schedule(intervals):
    """Choose the most non-overlapping meetings. Assume start < end."""
    chosen = []
    for start, end in sorted(intervals, key=lambda pair: pair[1]):
        if not chosen or start >= chosen[-1][1]:
            chosen.append((start, end))  # Earliest finish leaves more room.
    return chosen


if __name__ == "__main__":
    assert range_sums([2, 4, 1], [(0, 2), (1, 1)]) == [7, 4]
    assert best_window([-5, -2, -3], 2) == -5
    assert two_sum_sorted([1, 3, 3, 9], 6) == (1, 2)
    assert two_sum_sorted([2], 4) is None
    assert next_greater([2, 2, 5, 1]) == [5, 5, None, None]
    assert frequencies(["cat", "dog", "cat"]) == {"cat": 2, "dog": 1}
    assert schedule([(1, 5), (1, 3), (3, 4)]) == [(1, 3), (3, 4)]
    print("All six patterns passed.")
