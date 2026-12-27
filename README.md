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
    FileList.h       文件容器
    FileMap.h        查询数据库类
    Finance.h        财务管理
    Log.h            日志类
    Server.h         命令处理类
    StringStatic.h   定长字符串
    Users.h          用户管理类
    Utf8.h           UTF-8 解码与汉字校验
    Validator.h      Validator 功能
  src/             实现文件
    Books.cpp        书籍管理类
    Error.cpp        异常类
    Finance.cpp      财务管理
    Log.cpp          日志类
    main.cpp         主程序
    Server.cpp       命令处理类
    Users.cpp        用户管理类
    Utf8.cpp         UTF-8 解码与汉字校验
```

使用 CMake 构建（C++ 17），构建命令 `cmake -B build && cmake --build build`，本体同时兼容 Linux g++ 工具和 Windows MSVC 工具。

## 功能设计

书店系统分以下模块：用户模块，图书模块、日志模块、命令响应模块、文件映射表模块。

### 用户模块

- 注册：输入用户 ID、密码、用户名，检查用户 ID 占用，权限等级固定为 1，写入用户数据库。
- 登录：输入用户 ID、密码，读取用户数据库验证密码，密码正确则允许切换用户；若当前权限高于目标用户则不可省略密码。
- 修改密码：输入用户 ID、原密码，读取用户数据库验证密码，通过则写入新密码；权限为 7 时可省略原密码。
- 用户创建：输入用户 ID、密码、权限等级、用户名，检查用户 ID 占用，权限等级不得高于当前用户，创建成功且权限为 3 时登记为员工。
- 删除用户：输入用户 ID，需权限 7，且该用户未登录。
- 登出：撤销最近一次成功执行的 su。

### 图书模块

- 查询：输入 ISBN 号、作者名字、关键字、书名中的任意组合，读取图书数据库，输出查询结果，包括 ISBN 号、作者名字、关键字、书名、库存量、单价。
- 购买：输入 ISBN 号、购买数量，读取图书数据库验证存货，修改库存量并输出应付金额。
- 选中：输入 ISBN 号，选中该图书供后续修改与进货使用；若该 ISBN 不存在则先创建空记录。
- 进货：输入进货数量、进货总额，对当前选中的图书增加库存并记录支出。
- 信息录入：通过选中一个新 ISBN 后执行信息修改完成图书录入。
- 信息修改：输入 ISBN 号，以及作者名字、关键字、书名、定价的部分信息，读取图书数据库，校验并写入信息。

### 日志模块

- 写入：将某一次操作的用户名、操作信息写入日志；权限为 3 的用户操作经校验后记入员工日志。
- 查询采购与销售情况：读取与分析财务日志数据库，按 ISBN 输出采购金额/数量、销售金额/数量、利润及剩余库存。
- 查询盈利信息：输入查询笔数 count，读取与分析交易记录数据库，输出最近 count 笔的收入、支出；count 缺省时查询全部。
- 查询各员工的工作情况报告：读取与分析员工日志数据库，按操作顺序输出每位员工成功执行的操作。
- 查询系统整体工作日志：输出整体操作日志。

### 命令响应模块

- 输入：处理命令行输入，分词，校验用户权限，并转接各个其他模块。
- 登录：调用用户模块，切换当前登录用户；切换图书模块书籍选中表。
- 退出：quit / exit，结束程序运行。

支持的命令如下（方括号表示必填参数，圆括号表示可选参数）：

|命令|格式|权限|
|:-:|:-:|:-:|
|退出|quit / exit|0|
|登录|su [UserID] ([Password])?|0|
|登出|logout|1|
|注册|register [UserID] [Password] [Username]|0|
|修改密码|passwd [UserID] ([CurrentPassword])? [NewPassword]|1|
|创建用户|useradd [UserID] [Password] [Privilege] [Username]|3|
|删除用户|delete [UserID]|7|
|查询图书|show (-ISBN=\| -name="..." \| -author="..." \| -keyword="...")?|1|
|查询财务|show finance ([count])?|7|
|购买|buy [ISBN] [Quantity]|1|
|选中|select [ISBN]|3|
|修改图书|modify [-ISBN=...] [-name="..."] [-author="..."] [-keyword="..."] [-price=...]|3|
|进货|import [Quantity] [TotalCost]|3|
|整体日志|log|7|
|报表|report (finance \| employee)|7|

### 文件映射表模块

- 写入：向文件写入新数据。
- 查询：输入字段，按字段查询，返回对应信息。
- 修改：查询，并改变信息。

## 数据库设计

### 查询数据库

实现较为快速的插入、查找、删除。

用于：

- 用户： UserID 到用户信息的映射。
- 图书： ISBN 到所有图书信息的映射， BookName ， Author ， Keyword 到 ISBN 的映射。

具体的映射关系在下文类设计部分有详细叙述，在此仅提供通用模板结构的介绍。

文件结构如下：

|区域|说明|
|:-:|:-:|
|索引区|按顺序存放 TABLE_COUNT 个表的索引|
|块区|许多块|

用文字叙述：

- 查询数据库，由哈希分成 TABLE_COUNT 个表（模板参数 TableCount ，默认 128）。
- 表，由 INDEX_PER_TABLE_MAX 个索引组成（默认 512）。
- 索引，记录每个块的第一个 Key 以及在文件中的偏移量，按 Key 递增顺序有序。
- 索引区，按顺序存下 TABLE_COUNT 个表，空间按 INDEX_PER_TABLE_MAX 算，然而存储时并不对齐，只需要按顺序写即可。
- 块，包含 BLOCK_MAX_SIZE 对 (Key, Value) 对（默认 256），按先 Key 递增后 Value 递增顺序有序。
- 块区，按 BLOCK_MAX_SIZE 分配空间并对齐。
- 块满时分裂为两块，尽量把相同 Key 留在同一块，分裂位置受 SEPARATE_BOUNDARY（默认 16）约束。

### 文件容器

提供于 `FileList.h`，用于在文件与内存容器之间整体读写简单列表数据，构造函数从文件载入，析构时整体写回。

- FileSet 继承 std::set，元素有序且自动去重。用于维护 ISBN 列表、员工列表、财务日志 ISBN 列表。
- FileVector 继承 std::vector，保留插入顺序，支持下标访问。用于维护交易流水。

### 日志数据库

实现追加和区间信息的统计。

#### 交易记录数据库

以 FileVector 维护交易流水：第 i 项保存截至第 i 笔交易后的累计（收入、支出），第 0 项为初始的 (0, 0)。查询最近 count 笔时用末项与倒数第 count 项作差。

#### 员工工作情况数据库

维护员工的 UserID 到其成功操作记录的映射，以及员工列表（记录是否已删除）。

#### 财务日志数据库

维护 ISBN 到采购金额、采购数量、销售金额、销售数量的映射，提供按 ISBN 的利润统计。

#### 操作日志数据库

用文本文件存储信息，每一行一个操作，记录谁干了啥；如果发生错误，记录错误信息。

## 类、结构体设计

### 异常类

继承 std::runtime_error ，提供异常处理，声明于 Error.h ，实现于 Error.cpp 。异常类型为 BookstoreError ，携带字符串错误信息。

### 定长字符串类（模板类）

提供可比较的定长字符串，模板类提供于 StringStatic.h 。

模板参数说明如下：

```cpp
template <unsigned int length>
class String_Static
```

- length: 长度，必须为正数。

公有接口说明如下：

```cpp
char value_[length + 1] 
```

公有定长字符数组，保存以 '\0' 结尾的字符串。

```cpp
String_Static()
```

默认构造，令 value_[0] = '\0'。

```cpp
String_Static(const char *cstring)
```

从 C 字符串构造；若 cstring 为空指针，抛出 "String_Static: unknown error."；若 std::strlen(cstring) > length，抛出 "String_Static overflow!"；否则 std::strcpy 复制。

```cpp
bool operator==(const String_Static& a, const String_Static& b)
```

等 6 个比较运算符重载（<, <=, >, >=, ==, !=）。用 std::strcmp 实现，另提供 operator<< 输出。

### 查询数据库类（模板类）

提供文件维护的映射表，模板类提供于 FileMap.h 。

提供 Insert, Delete, Find 接口。

模板参数说明如下：

```cpp
template <typename KeyType, typename ValueType, int TableCount = 128>
class FileMap
```

- KeyType: Key 类型。
- ValueType: Value 类型。
- TableCount: 哈希分表数量，默认 128。

目前的实现（主要是由于哈希算法的实现）要求 Key 为 String_Static 类， Value 类型无特殊要求。

公有接口说明如下：

```cpp
explicit FileMap(const std::string &name)
```

打开或创建数据库文件。文件不存在时创建并初始化索引预留区；存在时读取索引。

```cpp
~FileMap()
```

析构时写回索引并关闭文件。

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
FileSet<ISBN> booklist_;

std::vector<std::optional<ISBN>> selected_;

FinanceRec finance_rec_;
```

- book_db_ 维护 ISBN 到其他所有信息的数据库。
- bookname_ 维护书名到 ISBN 的关系。
- author_ 维护作者到 ISBN 的关系。
- keyword_ 维护关键字到 ISBN 的关系。
- booklist_ 维护 ISBN 列表。
- selected_ 维护用户选取的书籍。
- finance_rec_ 维护交易的累计收入与支出，供 show finance 查询。

以上组成完整的图书信息管理数据库。

公有接口说明如下：

```cpp
BookManager();
```

初始化图书管理。

```cpp
std::vector<BookInfo> Show(std::optional<ISBN> isbn = std::nullopt, std::optional<BookName> bookname = std::nullopt, std::optional<Author> author = std::nullopt, std::optional<Keyword> keyword = std::nullopt);
```

返回按 ISBN 字典升序排列的满足要求的图书列表，不直接输出；由命令处理层格式化。

```cpp
Money Buy(ISBN isbn, Quantity quantity);
```

购买指定数量的指定图书（由于本系统不包括支付系统，故仅需减少库存），返回购买所需的总金额（由命令处理层输出），同时累加收入到 finance_rec_ 。

```cpp
void Select(ISBN isbn, size_t user_count);
```

以当前帐户选中指定图书（帐户登出后无需保存选中图书情况）；若该 ISBN 尚未录入，则创建空记录并加入 ISBN 列表。

```cpp
void Modify(std::optional<ISBN> isbn, std::optional<BookName> bookname, std::optional<Author> author, std::optional<Keywords> keywords, std::optional<Price> price, size_t user_count);
```

以指令中的信息更新选中图书的信息，并同步更新各索引。

```cpp
void Import(Quantity quantity, TotalCost total_cost, size_t user_count);
```

以指定交易总额购入指定数量的选中图书，增加其库存数，并记录支出。

```cpp
std::optional<ISBN> GetNowSelected();
```

返回当前选中的 ISBN ，供进货时记录财务日志使用。

以下是一些辅助类：

- ISBN 类：继承 String_Static<20> ，表示图书的 ISBN 号，构造时仅允许可见 ASCII 字符。
- 书名类、作者类、关键词类：均继承 String_Static<240> （可容纳 60 个四字节码点）；构造时校验不得含双引号，且每个码点必须是可见 ASCII、Unicode 汉字或白名单标点，长度按码点计不超过 60 。（详见 bonus）。
- 用户 ID 类、用户名类、密码类：均继承 String_Static<30> ；其中用户 ID、用户名与密码构造时仅允许可见 ASCII，用户 ID 与密码进一步限定为字母、数字及下划线。
- 权限类：封装权限等级，仅允许 0（游客）、1（顾客）、3（销售人员）、7（店长），其中字符串构造不接受 0 。提供 6 个比较运算符。
- 关键词列表类：继承 String_Static<240> ，提供构造（检验合法性），提供 Separate 方法，返回关键词 vector 。

### 钱管理类

以分为单位存储和处理钱，声明于 Finance.h ，实现于 Finance.cpp 。同时被财务记录使用。

维护数据结构如下：

```cpp
unsigned long long value_ = 0;
```

- value_ 以分为单位保存金额，避免浮点误差。

公有接口说明如下：

```cpp
Money() = default;
```

默认构造，金额初始化为 0 。

```cpp
explicit Money(const std::string &str);
```

从字符串构造（如 "12.34"），校验长度与字符集，最多两位小数。

```cpp
friend std::string std::to_string(const Money &rhs);
```

转换为字符串，保留两位小数。

```cpp
friend std::ostream &operator<<(std::ostream &os, const Money &rhs);
```

输出到流，保留两位小数。

```cpp
Money operator*(unsigned long long rhs);
```

乘以一个非负整数倍率，溢出时终止程序。

```cpp
Money &operator+=(Money rhs);
```

累加另一个金额，原地修改，溢出时终止程序。

```cpp
Money operator+(Money rhs);
```

返回两个金额之和。

```cpp
Money operator-(Money rhs);
```

返回两个金额之差；若结果为负则抛出异常。

```cpp
bool operator<(const Money &rhs) const { return value_ < rhs.value_; }
bool operator==(const Money &rhs) const { return value_ == rhs.value_; }
```

金额的大小比较与相等判断。

### 用户管理类

提供用户信息管理和登录信息管理功能，声明于 Users.h ，实现于 Users.cpp 。

维护数据结构如下：

```cpp
FileMap<UserID, std::tuple<UserName, Password, Privilege>> user_db_;

std::vector<std::pair<UserID, Privilege>> login_stack_;

EmployeeLog *elog_;
```

- user_db_ 维护 UserID 到用户名、密码、权限的数据库。
- login_stack_ 维护登录栈
- elog_ 指向员工日志，权限为 3 的用户创建、删除及操作时登记。

以上组成完整的用户管理数据库。

公有接口说明如下：

```cpp
UserManager(EmployeeLog *elog);
```

初始化用户管理器，并关联员工日志。

- 若找不到 root 用户，说明没有初始化过数据库，则创建一个 UserID 和 UserName 为 root ， Password 为 sjtu ，权限为 7 的用户。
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
size_t UserCount();
```

返回当前用户栈大小，用于维护 BookManager 那边的 select 栈。

```cpp
UserID GetNowUserID();
```

返回当前登录用户的 UserID ，用于写操作日志。

### 财务记录类

记录交易的编号和累计收入、支出。声明于 Finance.h ，实现于 Finance.cpp 。底层以 FileVector 保存流水，构造时读入、析构时写回。

```cpp
class FinanceRec;
```

公有接口说明如下：

```cpp
FinanceRec();
```

初始化财务日志。

```cpp
~FinanceRec();
```

析构时写回当前交易笔数。

```cpp
void Spend(const Money &money_spent);
```

记录一笔支出。

```cpp
void Earn(const Money &money_earned);
```

记录一笔收入。

```cpp
std::optional<std::pair<Money, Money>> Check(std::optional<long long> count);
```

查询最近 count 笔的收支（返回值为 (收入, 支出)）；count 缺省时查询全部，count 为 0 时返回空 optional 表示输出空行，count 超过历史笔数时抛出异常。

### 操作日志类

以文本文件记录每条命令的操作者与内容，并提供整体日志输出。声明于 Log.h ，实现于 Log.cpp 。

维护数据结构如下：

```cpp
std::fstream file_;
```

- file_ 为日志文件流，追加写入 `bkstolog.txt` 。

公有接口说明如下：

```cpp
Log(const std::string &name);
```

按文件名打开或创建日志文件；文件不存在时创建并写入初始化标记，每次启动均追加一条 Started 记录。

```cpp
~Log();
```

关闭日志文件。

```cpp
void InsertCmd(const UserID &userid, const std::string &cmd);
```

写入一条操作记录，包含操作者 UserID 与命令内容；游客（UserID 为空）记为 `<guest>` 。

```cpp
void InsertErr(const std::string &err);
```

写入一条错误信息。

```cpp
void print();
```

从文件开头逐行输出整体日志。

### 员工工作日志类

按 UserID 维护员工成功执行的操作记录（每条最多 200 字符）及员工列表。声明于 Log.h ，实现于 Log.cpp 。

维护数据结构如下：

```cpp
FileMap<UserID, String_Static<200>> employeelog_;
FileSet<std::pair<UserID, bool>> employeelst_;
```

- employeelog_ 维护员工 UserID 到其成功操作记录（单条最多 200 字符）的映射。
- employeelst_ 维护员工列表，bool 表示是否仍在职（删除后置为 false ，记录保留）。

公有接口说明如下：

```cpp
EmployeeLog();
```

初始化员工日志，打开相应数据文件。

```cpp
void AddEmployee(const UserID &userid);
```

登记一名在职员工。

```cpp
void DeleteEmployee(const UserID &userid);
```

将员工标记为已删除。

```cpp
void Insert(const UserID &userid, const std::string &cmd);
```

记录该员工一条成功执行的操作，命令超过 200 字符的部分被截断。

```cpp
void Show();
```

按员工输出姓名、在职状态、操作次数及所有成功操作记录。

### 财务日志类

按 ISBN 维护采购金额、采购数量、销售金额、销售数量，提供按 ISBN 的财务报告。声明于 Log.h ，实现于 Log.cpp 。

维护数据结构如下：

```cpp
FileMap<ISBN, std::tuple<Money, Quantity, Money, Quantity>> finance_log_;
FileSet<ISBN> isbnlist_;
```

- finance_log_ 维护 ISBN 到（采购金额、采购数量、销售金额、销售数量）的映射。
- isbnlist_ 维护出现过财务记录的 ISBN 列表。

公有接口说明如下：

```cpp
FinanceLog();
```

初始化财务日志，打开相应数据文件。

```cpp
void Spend(const ISBN &isbn, const Money &money_spent, const Quantity &quantity);
```

记录一笔进货支出，累加该 ISBN 的采购金额与采购数量。

```cpp
void Earn(const ISBN &isbn, const Money &money_earned, const Quantity &quantity);
```

记录一笔销售收入，累加该 ISBN 的销售金额与销售数量。

```cpp
void Check();
```

按 ISBN 输出财务报告，包括采购金额/数量、销售金额/数量、利润及剩余库存。

### 命令处理类

维护一个用户管理类、一个图书管理类和三个日志类（操作日志、员工日志、财务日志），提供 Execute 接口解析命令，WriteLogErr 接口记录错误信息。

除用户相关命令以外，权限验证在命令处理类完成，支持的命令见命令响应模块。全部的常规输出在本层完成。

## Bonus

### Validator

本项目实现了 Validator，实现于 Validator.h。

### 中文输入验证

本项目实现了书名、作者、关键词的中文支持。声明于 Utf8.h ，实现于 Utf8.cpp。

### GUI

本项目实现了 GUI。实现内容位于 gui 文件夹中。

使用 MFC 实现，仅支持 Windows 系统。

参见：

[系统安装手册](./gui/Install.md)

[用户手册](./gui/Users.md)

## 其他补充说明

我的 [需求分析文档](./docs/RequirementsAnalysis.md) 。
