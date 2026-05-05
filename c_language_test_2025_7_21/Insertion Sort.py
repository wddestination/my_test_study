def insertion_sort(arr):
    """
    插入排序的 Python 实现
    """
    # 从第二个元素（索引为1）开始遍历
    for i in range(1, len(arr)):
        key = arr[i]
        j = i - 1
        
        # 将大于 key 的元素向后移动一位
        while j >= 0 and arr[j] > key:
            arr[j + 1] = arr[j]
            j -= 1
            
        # 将 key 插入到正确的位置
        arr[j + 1] = key

if __name__ == "__main__":
    # 示例：从控制台读取输入并排序
    try:
        user_input = input("请输入需要排序的数字（用空格分隔）: ")
        # 将输入的字符串按空格分割，并转换为整数列表
        arr = [int(x) for x in user_input.split()]
        
        insertion_sort(arr)
        
        print("排序后的结果:")
        # 将排序后的整数列表转换回字符串并用空格连接输出
        print(" ".join(map(str, arr)))
    except ValueError:
        print("输入无效，请输入纯数字。")
    except EOFError:
        pass