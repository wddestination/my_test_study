# my_test_study

这是一个用于练习和测试的学习代码仓库。

## 目录结构

```
my_test_study/
├── README.md          # 项目说明
├── python/            # Python 练习代码
│   ├── basics.py      # 基础语法练习
│   └── test_basics.py # 单元测试
```

## 内容说明

- **python/basics.py** — 常用数据结构与算法的基础练习，包括列表、字典、字符串操作以及简单排序示例。
- **python/test_basics.py** — 对应的单元测试，可通过 `python -m pytest python/` 运行。

## 如何运行测试

```bash
cd python
python -m pytest test_basics.py -v
```
