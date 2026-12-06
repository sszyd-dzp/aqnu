# 程序设计综合实践 · 课程作业

安庆师范大学 · 计算机科学与技术 · 代子鹏（071225086）

## 目录

| 目录 | 内容 | 说明 |
|---|---|---|
| [`day01/`](day01/) | Git 与 GCC 编译流程 | 用 Git 管理代码，用 GCC 分阶段观察编译过程 |
| [`day02/`](day02/) | 图书管理系统项目 | 小组项目：数据结构综合应用 + 测试与文档 |

## 快速开始

**day01 编译实验**

```powershell
cd day01
gcc -E main.c -o main.i
gcc -S main.i -o main.s
gcc -c main.s -o main.o
gcc -c add.c  -o add.o
gcc main.o add.o -o app.exe
.\app.exe
```

**day02 图书管理系统**

```powershell
cd day02
gcc -Iinclude -std=c11 -Wall -Wextra -O0 -g src/*.c -o build/library.exe
.\build\library.exe
```

## 环境

- 操作系统：Windows 11
- 编译器：GCC 16.2.0（MinGW-w64 / UCRT64）
- 构建工具：GNU Make 4.4.1
- 编辑器：Visual Studio Code

## 说明

- 本仓库按课程要求以 `dayNN/` 组织，每讲一个目录，目录内自带 `README.md`。
- 编译产物（`*.o`、`*.exe`、`*.i`、`*.s`、`build/`）已通过 `.gitignore` 排除。
- 工程路径请使用纯英文目录：含中文时 GCC 链接阶段会报 `cannot open output file`。
