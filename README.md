# Bookstore-2026

[ACM班程序设计第五次大作业](https://github.com/ACMClassCourse-2026/Bookstore-2026)。作者：董皓宸。

## 功能概述

本项目为书店管理程序，提供用户登录验证及权限管理，书籍信息及库存管理，日志功能。提供基本的 CLI 接口。

## 主体逻辑说明

本项目维护两个查询数据库，即用户数据库和书籍数据库，存储在文件中，能够较为高效地查找；同时维护日志数据，处理日志及整理。

## 代码文件结构

仓库的代码结构如下：

```text
./
  include/         头文件
    Books.h          书籍管理类
    Error.h          异常类
    FileMap.h        查询数据库类
    Log.h            日志类
    Server.h         命令处理类
    String.h         定长字符串
    Users.h          用户管理类
    Wchar.h          宽字节字符控制
  src/             实现文件
    Books.cpp        书籍管理类
    Error.cpp        异常类
    Log.cpp          日志类
    main.cpp         主程序
    Server.cpp       命令处理类
    Users.cpp        用户管理类
```

## 功能设计

书店系统分以下模块：用户模块，图书模块、日志模块、命令响应模块、数据管理模块。

### 用户模块

- 注册：输入用户名、密码、权限等级，检查用户名占用，若不占用则写入用户数据库。
- 登录：输入用户名、密码，读取用户数据库验证密码，密码正确则允许切换用户。
- 修改密码：输入用户名、原密码，读取用户数据库验证密码，通过则，写入新密码。
- 用户创建：输入用户名、密码、权限等级，检查用户名占用，若不占用则写入用户数据库。（销售人员）

### 图书模块

- 查询：输入 ISBN 号、作者名字、关键字、书名中的任意组合，读取图书数据库，输出查询结果，包括 ISBN 号、作者名字、关键字、书名、库存量、单价。（顾客）
- 购买：输入 ISBN 号、购买数量，读取图书数据库验证存货，修改库存量。（顾客）
- 进货：输入 ISBN 号、进货数量、进货价格，读取图书数据库验证存货，修改库存量。（销售人员）
- 信息录入：输入 ISBN 号、作者名字、关键字、书名、定价的所有信息，读取图书数据库，校验并写入信息。（销售人员）
- 信息修改：输入 ISBN 号，以及作者名字、关键字、书名、定价的部分信息，读取图书数据库，校验并写入信息。（销售人员）

### 日志模块

- 写入：将某一次操作的用户名、操作信息写入日志。（系统）
- 查询采购信息：读取与分析日志数据库，按照采购顺序输出采购图书的 ISBN 号、数量、单价等（店长）
- 查询销售情况：读取与分析日志数据库，按照销售顺序输出售出图书的 ISBN 号、数量、单价等（店长）
- 查询盈利信息：输入查询时间，读取与分析日志数据库，输出该段时间的收入，支出以及利润（店长）
- 查询各员工的工作情况报告：输入员工用户名，读取与分析日志数据库，按操作顺序输出每次操作类型及其对象（店长）
- 查询系统整体工作日志：输出整体日志（店长）

### 命令响应模块

- 输入：处理命令行输入，分词，校验用户权限，并转接各个其他模块。
- 登录：调用用户模块，切换当前登录用户。

### 数据管理模块

- 写入：向文件写入新数据。（系统）
- 查询：输入字段，按字段查询，返回对应信息。（系统）
- 修改：查询，并改变信息。（系统）

## 数据库设计

### 查询数据库

实现较为快速的插入、查找、删除。

用于：

- 用户： UserID 到用户信息的映射。
- // todo

文件结构如下：

|区域|说明|
|:-:|:-:|
|索引区|按顺序存放 TABLE_COUNT 个表的索引|
|块区|许多块|

用文字叙述：

- 查询数据库，由哈希分成 TABLE_COUNT 个表。
- 表，由 INDEX_PER_TABLE_MAX 个索引组成。
- 索引，记录每个块的第一个 Key 以及在文件中的偏移量，按 Key 递增顺序有序。
- 索引区，按顺序存下 TABLE_COUNT 个表，空间按 INDEX_PER_TABLE_MAX 算，然而存储时并不对齐，只需要按顺序写即可。
- 块，包含 BLOCK_MAX_SIZE 对 (Key, Value) 对，按先 Key 递增后 Value 递增顺序有序。
- 块区，按 BLOCK_MAX_SIZE 分配空间并对齐。

### 日志数据库

实现追加和区间信息的统计。

// todo

## 类、结构体设计

### 异常类

继承 std::runtime_error ，提供异常处理，声明于 Error.h ，实现于 Error.cpp 。

### 定长字符串类（模板类）

提供可比较的定长字符串，模板类提供于 String.h 。

模板参数说明如下：

```cpp
class String_Static<unsigned int length>
```

- length: 长度，必须为正数。

公有接口说明如下：

```cpp
Char value_[length + 1] 
```

公有定长字符数组，保存以 '\0' 结尾的字符串。

```cpp
String_Static()
```

默认构造，令 value_[0] = '\0'。

```cpp
String_Static(const Char *cstring)
```

从 C 字符串构造；若 Strlen(cstring) > length，抛出 "String_Static overflow!"；否则 Strcpy 复制。

```cpp
bool operator==(const String_Static& a, const String_Static& b)
```

等 6 个比较运算符重载。用 Strcmp 实现。

### 查询数据库类（模板类）

提供文件维护的映射表，模板类提供于 FileMap.h 。

提供 Insert, Delete, Find 接口。

模板参数说明如下：

```cpp
class FileMap<class KeyType, class ValueType>
```

- KeyType: Key 类型。
- ValueType: Value 类型。

要求他们都需要能够比较。

公有接口说明如下：

```cpp
explicit FileMap(const String &name)
```

打开或创建数据库文件。文件不存在时创建并初始化索引预留区；存在时读取索引。

```cpp
void Insert(const KeyType &key, ValueType value) 
```

插入一个 (key, value)。按哈希选择分表，定位块，块内按 (key, value) 有序插入；块满时分裂。

```cpp
void Delete(const KeyType &key, ValueType value) 
```

删除一个匹配的 (key, value)。遍历可能包含该 key 的块；删除后块为空则从索引删除该块；非空块首 key 变化时更新索引。

```cpp
std::vector<ValueType> Find(const KeyType &key) 
```

查找 key 对应的所有 value，返回排序后的 std::vector\<ValueType\>；未找到返回空 vector 。

### 图书管理类

// todo

### 用户管理类

提供用户信息管理和登录信息管理功能，声明于 Users.h ，实现于 Users.cpp 。

公有接口说明如下：

```cpp
UserManager();
```

初始化用户管理器。

- 若找不到 root 用户，说明没有初始化过数据库，则创建一个 UserID 和 UserName 为 root ， Password 为 sjtu 的用户。
- 往登录栈中放入一个 UserID 为空，权限为 0 的游客。

```cpp
void Su(UserID userid, std::optional<Password> passwd);
```

登录：使登录帐户变为已登录状态，当前帐户变为该帐户。

```cpp
void Logout();
```

注销：撤销最后一次成功执行的 su 指令效果。

```cpp
 void Register(UserID userid, Password passwd, UserName username);
```

注册信息如指令格式所示，权限等级为 {1} 的帐户。

```cpp
void Passwd(UserID userid, std::optional<Password> cur_passwd, Password new_passwd);
```

修改指定帐户的密码。

```cpp
void Useradd(UserID userid, Password passwd, Privilege privilege, UserName username);
```

创建信息如指令格式所示的帐户。

```cpp
void Delete(UserID userid);
```

删除指定帐户。

### 命令处理类

维护一个用户管理类和一个图书管理类，提供 Execute 接口解析命令。

// todo

## 其他补充说明

我的 [需求分析文档](./docs/RequirementsAnalysis.md) 。
