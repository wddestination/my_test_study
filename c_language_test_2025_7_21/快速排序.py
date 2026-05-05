import sys


def quick_sort(arr):
  if len(arr) <= 1:
    return arr
  pivot_index = len(arr) // 2
  pivot = arr[pivot_index]
  left = []
  mid = []
  right = []
  for num in arr:
    if num < pivot:
      left.append(num)
    elif num > pivot:
      right.append(num)
    else:
      mid.append(num)
  return quick_sort(left) + mid + quick_sort(right)


#------------主程序----------#
if __name__ == "__main__":
  try:
    input_data = sys.stdin.read().split()
    if not input_data:
      sys.exit()

    n = int(input_data[0])
    arr = [int(x) for x in input_data[1:n + 1]]
    sorted_arr = quick_sort(arr)
    print(" ".join(map(str, sorted_arr)))
  except ValueError:
    print("输入必须是整数", file=sys.stderr)