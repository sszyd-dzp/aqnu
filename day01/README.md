# Day 01：Git 与 GCC 编译流程

本讲完成一个小程序：用 Git 建立仓库、在分支上实现 `add` 函数、合并回 `main` 并推送到远程；
再用 GCC 的 `-E`、`-S`、`-c`、`-o` 分阶段观察源文件到可执行文件的转换过程。

## 文件

| 文件 | 说明 |
|---|---|
| `main.c` | 程序入口，调用 `add(2, 3)` 并打印结果 |
| `add.c` | `add` 函数的实现，在 `feature/add` 分支上完成 |

## 源码

`main.c`

```c
#include <stdio.h>

int add(int a, int b);

int main(void)
{
    printf("%d\n", add(2, 3));
    return 0;
}
```

`add.c`

```c
int add(int a, int b)
{
    return a + b;
}
```

## 编译四阶段

```powershell
gcc -E main.c -o main.i      # 预处理：展开头文件与宏，仍是 C 文本
gcc -E add.c  -o add.i
gcc -S main.i -o main.s      # 编译：C 转汇编文本
gcc -S add.i  -o add.s
gcc -c main.s -o main.o      # 汇编：汇编转目标文件（二进制，未链接）
gcc -c add.s  -o add.o
gcc main.o add.o -o app.exe  # 链接：目标文件合成可执行文件
.\app.exe
```

运行结果：

```text
5
```

## 各阶段说明

| 选项 | 停在哪一步 | 产物 | 能否直接运行 |
|---|---|---|---|
| `-E` | 预处理 | `.i`（C 文本） | 否 |
| `-S` | 编译 | `.s`（汇编文本） | 否 |
| `-c` | 汇编 | `.o`（目标文件） | 否，符号地址未确定 |
| `-o` | 链接 | `.exe` | 是 |

## Git 操作过程

```powershell
git init -b main
git add main.c && git commit -m "添加 main 函数"
git add .gitignore && git commit -m "忽略构建产物"
git switch -c feature/add
git add add.c && git commit -m "在分支实现 add 函数"
git switch main && git merge feature/add
git push -u origin main
```

分支合并后 `git log --oneline --graph --all`：

```text
* 4f2fd28 (HEAD -> main, origin/day1, feature/add) 在分支实现 add 函数
* c93a3c8 忽略构建产物
* c02d4a5 添加 main 函数
* b236f6f wrote a readme file
```

## 遇到的问题

1. **`gcc -- version` 报 `unknown option: --`**：`--version` 中间不能有空格。
2. **中文路径下链接失败**：报 `ld.exe: cannot open output file ... No such file or directory`。
   把工程放到纯英文路径（如 `C:\Users\<用户名>\Desktop\git`）后正常。
3. **`make` 未安装**：本讲用 GCC 直接编译，不依赖 Makefile。

## 结论

- 三次提交完成，分支已合并并推送到远程。
- 四个编译阶段产物齐全，`app.exe` 输出 `5`。
- 增量编译与头文件依赖留到 day02 的 Makefile 中处理。
