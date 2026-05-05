"""
Python 基础练习：常用数据结构与算法示例
"""


# ---------- 列表操作 ----------

def reverse_list(lst):
    """返回列表的反转副本，不修改原列表。"""
    return lst[::-1]


def remove_duplicates(lst):
    """去除列表中的重复元素，保持原顺序。"""
    seen = set()
    result = []
    for item in lst:
        if item not in seen:
            seen.add(item)
            result.append(item)
    return result


# ---------- 字符串操作 ----------

def is_palindrome(s):
    """判断字符串是否为回文（忽略大小写和空格）。"""
    cleaned = s.replace(" ", "").lower()
    return cleaned == cleaned[::-1]


def count_words(text):
    """统计字符串中每个单词出现的次数，返回字典。"""
    words = text.lower().split()
    counts = {}
    for word in words:
        counts[word] = counts.get(word, 0) + 1
    return counts


# ---------- 排序算法 ----------

def bubble_sort(lst):
    """冒泡排序，返回排序后的新列表。"""
    arr = list(lst)
    n = len(arr)
    for i in range(n):
        for j in range(0, n - i - 1):
            if arr[j] > arr[j + 1]:
                arr[j], arr[j + 1] = arr[j + 1], arr[j]
    return arr


def binary_search(lst, target):
    """二分查找，在已排序列表中查找 target，返回索引，未找到返回 -1。"""
    left, right = 0, len(lst) - 1
    while left <= right:
        mid = (left + right) // 2
        if lst[mid] == target:
            return mid
        elif lst[mid] < target:
            left = mid + 1
        else:
            right = mid - 1
    return -1


# ---------- 字典操作 ----------

def merge_dicts(*dicts):
    """合并多个字典，后面的字典值覆盖前面的同名键。"""
    result = {}
    for d in dicts:
        result.update(d)
    return result


if __name__ == "__main__":
    print("=== 列表操作 ===")
    sample = [3, 1, 4, 1, 5, 9, 2, 6]
    print("原列表:", sample)
    print("反转:", reverse_list(sample))
    print("去重:", remove_duplicates(sample))

    print("\n=== 字符串操作 ===")
    print("'racecar' 是回文?", is_palindrome("racecar"))
    print("'hello' 是回文?", is_palindrome("hello"))
    print("词频统计:", count_words("the quick brown fox jumps over the lazy dog"))

    print("\n=== 排序 & 查找 ===")
    numbers = [64, 34, 25, 12, 22, 11, 90]
    sorted_numbers = bubble_sort(numbers)
    print("冒泡排序:", sorted_numbers)
    idx = binary_search(sorted_numbers, 25)
    print("二分查找 25 的索引:", idx)

    print("\n=== 字典合并 ===")
    d1 = {"a": 1, "b": 2}
    d2 = {"b": 3, "c": 4}
    print("合并结果:", merge_dicts(d1, d2))
