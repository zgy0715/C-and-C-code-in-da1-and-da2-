# C/C++ 代码合集 - 大一和大二

> 收录了大一和大二期间学习 C/C++ 和数据结构时编写的全部代码，涵盖基础语法、数据结构实验、算法实现和课程作业。

## 项目简介

本仓库整理了我在大学前两年学习编程课程时编写的代码，按照**课程类型**和**知识模块**进行了分类整理，方便回顾和查阅。

- **编程语言**：C语言、C++
- **IDE**：Visual Studio、Code::Blocks、Dev-C++
- **主要内容**：C/C++ 基础语法、数据结构与算法、课程作业

---

## 目录结构

```
.
├── C-Basics/                    # C语言基础
│   ├── hello-world/            Hello World 入门程序
│   ├── multiplication-table/   九九乘法表
│   └── misc/                   其他C语言练习（main.c, Untitled-1.c）
│
├── CPP-Basics/                  # C++基础
│   ├── functions/              函数定义与调用练习
│   ├── pointers/               指针相关练习
│   ├── strings/                字符串处理
│   ├── files/                  文件读写操作
│   ├── test/                   测试代码（类、对象、头文件）
│   └── misc/                   其他C++练习
│
├── DataStructures/              # 数据结构
│   ├── LinearList/             线性表
│   │   ├── 单链表实现
│   │   ├── 双向链表实现
│   │   └── 链栈实现
│   ├── Stack-Queue/            栈和队列
│   │   ├── 栈的基本操作
│   │   └── 队列的应用
│   ├── Tree/                   树
│   │   └── 二叉树相关操作
│   └── Graph/                  图
│       ├── 图的遍历（DFS/BFS）
│       ├── 邻接矩阵/邻接表
│       └── 弗洛伊德最短路径算法
│
├── Algorithms/                  # 算法
│   ├── Sorting/                排序算法
│   │   ├── 选择排序
│   │   └── 其他排序实现
│   └── Huffman/                哈夫曼编码与压缩
│       ├── 哈夫曼树构建
│       ├── 最小堆实现
│       └── 文件压缩/解压缩
│
├── Luogu/                       # 洛谷算法题
│   └── luogu.cpp              算法竞赛练习题
│
└── Assignments/                 # 课程作业与实验
    ├── 25年作业2.cpp            2025年课程作业
    ├── 25年作业四.cpp           2025年课程作业
    ├── 25年实验一.cpp           2025年实验
    ├── 25年实验四.cpp           2025年实验
    ├── 作业1.cpp               课程作业
    ├── 作业2.cpp               课程作业
    ├── 做题1.cpp               练习题
    ├── 编程作业.cpp            编程作业
    ├── 程序作业2.cpp           程序作业
    ├── 第一题.cpp              作业题目
    ├── 头歌考试.cpp            头歌平台考试
    ├── 实验二.cpp - 实验六.cpp  各次实验
    └── 实验五2/56.cpp          实验扩展
```

---

## 各模块说明

### 1. C-Basics (C语言基础)

入门阶段的基础练习，包括：
- **Hello World** - 第一个C程序
- **九九乘法表** - 循环嵌套练习
- **main.c / Untitled-1.c** - 其他基础练习

### 2. CPP-Basics (C++基础)

C++语言特性学习：
- **函数** - 函数定义、重载、参数传递
- **指针** - 指针基础、指针与数组
- **字符串** - string类的使用
- **文件操作** - 文件读写
- **测试** - 类和对象的练习

### 3. DataStructures (数据结构)

核心数据结构实验：
- **线性表** - 单链表、双向链表、链栈的完整实现
- **栈和队列** - 栈的应用（如表达式求值）
- **树** - 二叉树的创建、遍历
- **图** - 图的存储结构、遍历算法、最短路径

### 4. Algorithms (算法)

经典算法实现：
- **排序算法** - 选择排序等基础排序
- **哈夫曼编码** - 完整的哈夫曼压缩系统，包括：
  - 哈夫曼树构建
  - 最小堆实现
  - 文件压缩与解压缩

### 5. Luogu (洛谷刷题)

在洛谷平台上的算法练习题。

### 6. Assignments (课程作业)

大一和大二各次课程作业和实验代码。

---

## 环境要求

| 项目 | 要求 |
|------|------|
| 编译器 | GCC / G++ / MSVC (Visual Studio) |
| IDE | Visual Studio 2019+ / Code::Blocks / Dev-C++ |
| 操作系统 | Windows |
| C++标准 | C++11 或更高 |

---

## 使用方法

### 克隆仓库

```bash
git clone https://github.com/zgy0715/C-and-C-code-in-da1-and-da2-.git
cd C-and-C-code-in-da1-and-da2-
```

### 编译运行

**方法一：使用 Visual Studio**
1. 打开 `.sln` 文件（如果有）
2. 选择 Release 或 Debug 配置
3. 按 F5 运行

**方法二：使用命令行**
```bash
# 编译单个文件
g++ -o output.exe main.cpp
./output.exe

# 编译多个文件
g++ -o output.exe *.cpp *.h
./output.exe
```

**方法三：使用 Dev-C++**
1. 打开 `.cpp` 文件
2. 按 F11 编译运行

---

## 文件说明

| 扩展名 | 说明 |
|--------|------|
| `.c` | C语言源文件 |
| `.cpp` | C++源文件 |
| `.h` | 头文件 |
| `.sln` | Visual Studio 解决方案文件 |
| `.vcxproj` | Visual Studio 项目文件 |

---

## License

MIT License

---

## 联系方式

GitHub: [zgy0715](https://github.com/zgy0715)
