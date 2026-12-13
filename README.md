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
    Finance.h        财务管理
    Log.h            日志类
    Server.h         命令处理类
    StringStatic.h   定长字符串
    Users.h          用户管理类
    WideChar.h       宽字节字符控制
  src/             实现文件
    Books.cpp        书籍管理类
    Error.cpp        异常类
    Finance.cpp      财务管理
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
- 图书： ISBN 到所有图书信息的映射， BookName ， Author ， Keyword 到 ISBN 的映射，以及空白到 ISBN 的映射，用于提供 ISBN 列表。

具体的映射关系在下文类设计部分有详细叙述，在此仅提供通用模板结构的介绍。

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

#### 交易日志数据库

维护交易笔数到收入累加器、支出累加器的映射。

#### 员工工作情况数据库

维护员工的 UserID 到收入累加器、支出累加器的映射。

#### 操作日志数据库

考虑直接用 ASCII 文件存储信息，每一行一个操作，记录谁干了啥，结果是否成功，为何失败。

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

目前的实现（主要是由于哈希算法的实现）要求 Key 为 String_Static 类， Value 类型无特殊要求。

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

提供图书和库存信息的管理，声明于 Books.h ，实现于 Books.cpp 。

维护以下数据结构：

```cpp
    FileMap<ISBN, std::tuple<BookName, Author, Keywords, Price, TotalCost, Quantity>> book_db_;
    FileMap<BookName, ISBN> bookname_;
    FileMap<Author, ISBN> author_;
    FileMap<Keyword, ISBN> keyword_;
    FileMap<String_Static<2>, ISBN> booklist_;

    std::vector<std::optional<ISBN>> selected_;
```

- book_db_ 维护 ISBN 到其他所有信息的数据库。
- bookname_ 维护书名到 ISBN 的关系。
- author_ 维护作者到 ISBN 的关系。
- keyword_ 维护关键字到 ISBN 的关系。
- booklist_ 维护 ISBN 列表。
- selected_ 维护用户选取的书籍。

以上组成完整的图书信息管理数据库。

公有接口说明如下：

```cpp
BookManager();
```

初始化图书管理。

```cpp
    void Show(std::optional<ISBN> isbn = std::nullopt, std::optional<BookName> bookname = std::nullopt, std::optional<Author> author = std::nullopt, std::optional<Keyword> keyword = std::nullopt);
```

以 ISBN 字典升序依次输出满足要求的图书信息。

```cpp
    void Buy(ISBN isbn, Quantity quantity);
```

购买指定数量的指定图书（由于本系统不包括支付系统，故仅需减少库存），以浮点数输出购买图书所需的总金额。

```cpp
    void Select(ISBN isbn, int user_count);
```

以当前帐户选中指定图书（帐户登出后无需保存选中图书情况）。

```cpp
    void Modify(std::optional<ISBN> isbn, std::optional<BookName> bookname, std::optional<Author> author, std::optional<Keywords> keywords, std::optional<Price> price, int user_count);
```

以指令中的信息更新选中图书的信息。

```cpp
    void Import(Quantity quantity, TotalCost total_cost, int user_count);
```

以指定交易总额购入指定数量的选中图书，增加其库存数。

以下是一些辅助类：

#### 钱管理类

以分为单位存储和处理钱，提供钱的加法、乘法、减法、比较、构造（校验合法性）和输出等。

声明于 Finance.h ，实现于 Finance.cpp。同时被财务日志使用。

```cpp
class Money
{
    unsigned long long value_ = 0;

public:
    Money() = default;
    explicit Money(const String &str);
    friend Myostream &operator<<(Myostream &os, const Money &rhs);
    Money operator*(long long rhs);
    Money &operator+=(Money rhs);
    Money operator+(Money rhs);
    Money operator-(Money rhs);
    bool operator<(const Money &rhs) const { return value_ < rhs.value_; };
    bool operator==(const Money &rhs) const { return value_ == rhs.value_; };
};
```

#### 关键词列表类

继承 String_Static<60> ，提供构造（检验合法性），提供 Separate 方法，返回关键词 vector 。

```cpp
class Keywords : public String_Static<60>
{
public:
    Keywords(const String &str =_T(""));
    std::vector<Keyword> Separate();
};
```

### 用户管理类

提供用户信息管理和登录信息管理功能，声明于 Users.h ，实现于 Users.cpp 。

维护数据结构如下：

```cpp
FileMap<UserID, std::tuple<UserName, Password, Privilege>> user_db_;

std::vector<std::pair<UserID, Privilege>> login_stack_;
```

- user_db_ 维护 UserID 到用户名、密码、权限的数据库。
- login_stack_ 维护登录栈

以上组成完整的用户管理数据库。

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

```cpp
bool CheckPrivilege(Privilege required_privilege);
```

返回当前登录用户权限是否大于等于 [required_privilege]。

```cpp
int UserCount();
```

返回当前用户栈大小，用于维护 BookManager 那边的 select 栈。

### 交易日志类

记录交易的编号和累计收入、支出。声明于 Finance.h ，实现于 Finance.cpp 。

```cpp
class FinanceLog;
```

公有接口说明如下：

```cpp
    FinanceLog();
```

初始化财务日志。

```cpp
    void Spend(const Money &money_spent);
```

记录一笔支出。

```cpp
    void Earn(const Money &money_earned);
```

记录一笔收入。

```cpp
    void Check(std::optional<long long> count);
```

查询最近 count 笔的收支。

### 命令处理类

维护一个用户管理类和一个图书管理类，提供 Execute 接口解析命令。

进行图书管理命令相关权限验证。

## 其他补充说明

我的 [需求分析文档](./docs/RequirementsAnalysis.md) 。
