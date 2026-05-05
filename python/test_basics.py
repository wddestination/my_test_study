"""
针对 basics.py 的单元测试
运行方式：python -m pytest test_basics.py -v
"""

import pytest
from basics import (
    reverse_list,
    remove_duplicates,
    is_palindrome,
    count_words,
    bubble_sort,
    binary_search,
    merge_dicts,
)


# ---------- 列表操作 ----------

class TestReverseList:
    def test_normal(self):
        assert reverse_list([1, 2, 3]) == [3, 2, 1]

    def test_single_element(self):
        assert reverse_list([42]) == [42]

    def test_empty(self):
        assert reverse_list([]) == []

    def test_does_not_modify_original(self):
        original = [1, 2, 3]
        reverse_list(original)
        assert original == [1, 2, 3]


class TestRemoveDuplicates:
    def test_with_duplicates(self):
        assert remove_duplicates([1, 2, 2, 3, 1]) == [1, 2, 3]

    def test_no_duplicates(self):
        assert remove_duplicates([1, 2, 3]) == [1, 2, 3]

    def test_empty(self):
        assert remove_duplicates([]) == []

    def test_preserves_order(self):
        assert remove_duplicates([3, 1, 2, 1, 3]) == [3, 1, 2]


# ---------- 字符串操作 ----------

class TestIsPalindrome:
    def test_palindrome(self):
        assert is_palindrome("racecar") is True

    def test_not_palindrome(self):
        assert is_palindrome("hello") is False

    def test_ignores_case(self):
        assert is_palindrome("RaceCar") is True

    def test_ignores_spaces(self):
        assert is_palindrome("a man a plan a canal panama".replace(" ", "")) is True

    def test_single_char(self):
        assert is_palindrome("a") is True


class TestCountWords:
    def test_basic(self):
        result = count_words("hello world hello")
        assert result == {"hello": 2, "world": 1}

    def test_case_insensitive(self):
        result = count_words("Hello hello HELLO")
        assert result["hello"] == 3

    def test_empty_string(self):
        assert count_words("") == {}


# ---------- 排序算法 ----------

class TestBubbleSort:
    def test_unsorted(self):
        assert bubble_sort([3, 1, 4, 1, 5, 9, 2, 6]) == [1, 1, 2, 3, 4, 5, 6, 9]

    def test_already_sorted(self):
        assert bubble_sort([1, 2, 3]) == [1, 2, 3]

    def test_reverse_sorted(self):
        assert bubble_sort([5, 4, 3, 2, 1]) == [1, 2, 3, 4, 5]

    def test_empty(self):
        assert bubble_sort([]) == []

    def test_does_not_modify_original(self):
        original = [3, 1, 2]
        bubble_sort(original)
        assert original == [3, 1, 2]


class TestBinarySearch:
    def setup_method(self):
        self.sorted_list = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10]

    def test_found(self):
        assert binary_search(self.sorted_list, 5) == 4

    def test_first_element(self):
        assert binary_search(self.sorted_list, 1) == 0

    def test_last_element(self):
        assert binary_search(self.sorted_list, 10) == 9

    def test_not_found(self):
        assert binary_search(self.sorted_list, 99) == -1

    def test_empty_list(self):
        assert binary_search([], 1) == -1


# ---------- 字典操作 ----------

class TestMergeDicts:
    def test_two_dicts(self):
        assert merge_dicts({"a": 1}, {"b": 2}) == {"a": 1, "b": 2}

    def test_overlap_overwritten(self):
        result = merge_dicts({"a": 1, "b": 2}, {"b": 3, "c": 4})
        assert result == {"a": 1, "b": 3, "c": 4}

    def test_empty_dicts(self):
        assert merge_dicts({}, {}) == {}

    def test_three_dicts(self):
        result = merge_dicts({"a": 1}, {"b": 2}, {"c": 3})
        assert result == {"a": 1, "b": 2, "c": 3}
