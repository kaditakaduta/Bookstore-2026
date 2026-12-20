// Users.h: 用户管理类

#pragma once

#include "FileMap.h"
#include <optional>

class EmployeeLog;

// 用户 ID 类。
class UserID : public String_Static<30>
{
public:
    UserID(const std::string &str = "");
};

// 用户名类。
class UserName : public String_Static<30>
{
public:
    UserName(const std::string &str = "");
};

// 密码类。
class Password : public String_Static<30>
{
public:
    Password(const std::string &str = "");
};

// 权限类。
class Privilege
{
    int value_;

public:
    // 来自 int 的构造，默认构造为 0。
    Privilege(int value = 0);

    // 来自字符串的构造，只允许 1/3/7 。
    Privilege(const std::string &str);
    bool operator!=(Privilege rhs) const;
    bool operator<=(Privilege rhs) const;
    bool operator<(Privilege rhs) const;
    bool operator>=(Privilege rhs) const;
    bool operator==(Privilege rhs) const;
};

// 用户管理类。
class UserManager
{

    // 用户ID到用户信息的映射
    FileMap<UserID, std::tuple<UserName, Password, Privilege>> user_db_;

    // 登录栈
    std::vector<std::pair<UserID, Privilege>> login_stack_;

    EmployeeLog *elog_;

public:
    // 初始化用户管理器
    UserManager(EmployeeLog *elog);

    // {0} su [UserID] ([Password])?
    // 使登录帐户变为已登录状态，当前帐户变为该帐户。
    void Su(UserID userid, std::optional<Password> passwd);

    // {1} logout
    // 撤销最后一次成功执行的 su 指令效果。
    void Logout();

    // {0} register [UserID] [Password] [Username]
    // 注册信息如指令格式所示，权限等级为 {1} 的帐户。
    void Register(UserID userid, Password passwd, UserName username);

    // {1} passwd [UserID] ([CurrentPassword])? [NewPassword]
    // 修改指定帐户的密码。
    void Passwd(UserID userid, std::optional<Password> cur_passwd, Password new_passwd);

    // {3} useradd [UserID] [Password] [Privilege] [Username]
    // 创建信息如指令格式所示的帐户。
    void Useradd(UserID userid, Password passwd, Privilege privilege, UserName username);

    // {7} delete [UserID]
    // 删除指定帐户。
    void Delete(UserID userid);

    // 验证当前权限是否大于等于 [required_privilege]。
    bool CheckPrivilege(Privilege required_privilege);

    // 获取当前用户栈大小。
    size_t UserCount();

    // 获取当前用户 ID 。
    UserID GetNowUserID();
};