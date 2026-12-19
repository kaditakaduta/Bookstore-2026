// Users.cpp: 用户管理类 实现文件

#include "Users.h"
#include "Log.h"

// 初始化用户管理器
UserManager::UserManager(EmployeeLog *elog) : user_db_(_T("usrdatab.dat")), elog_(elog)
{
    if (user_db_.Find(UserID(_T("root"))).size() == 0)
    {
        user_db_.Insert(UserID(_T("root")), std::make_tuple(UserName(_T("root")), Password(_T("sjtu")), 7));
    }
    login_stack_.push_back({UserID(_T("")), 0});
}

// {0} su [UserID] ([Password])?
// 使登录帐户变为已登录状态，当前帐户变为该帐户。
void UserManager::Su(UserID userid, std::optional<Password> passwd)
{
    auto res = user_db_.Find(userid);
    // 如果该帐户不存在则操作失败；
    if (res.empty())
    {
        throw BookstoreError(_T("Su: UserID does not exist."));
    }
    // 如果密码错误则操作失败；
    if (passwd.has_value() && passwd != std::get<1>(res[0]))
    {
        throw BookstoreError(_T("Su: Password wrong."));
    }
    // 如果当前帐户权限等级高于登录帐户则可以省略密码。
    if (!passwd.has_value() && login_stack_.back().second <= std::get<2>(res[0]))
    {
        throw BookstoreError(_T("Su: Unauthorized."));
    }
    login_stack_.push_back({userid, std::get<2>(res[0])});
}

// {1} logout
// 撤销最后一次成功执行的 su 指令效果。
void UserManager::Logout()
{
    if (login_stack_.back().second < 1)
    {
        throw BookstoreError(_T("Logout: Unauthorized."));
    }
    // 如无已登录帐户则操作失败。
    if (login_stack_.size() <= 1)
    {
        throw BookstoreError(_T("Logout: No user logged in."));
    }
    login_stack_.pop_back();
}

// {0} register [UserID] [Password] [Username]
// 注册信息如指令格式所示，权限等级为 {1} 的帐户。
void UserManager::Register(UserID userid, Password passwd, UserName username)
{
    // 如果 [UserID] 与已注册帐户重复则操作失败。
    if (!user_db_.Find(userid).empty())
    {
        throw BookstoreError(_T("Register: UserID already used."));
    }
    user_db_.Insert(userid, std::make_tuple(username, passwd, 1));
}

// {1} passwd [UserID] ([CurrentPassword])? [NewPassword]
// 修改指定帐户的密码。
void UserManager::Passwd(UserID userid, std::optional<Password> cur_passwd, Password new_passwd)
{
    if (login_stack_.back().second < 1)
    {
        throw BookstoreError(_T("Passwd: Unauthorized."));
    }
    auto res = user_db_.Find(userid);
    // 如果该帐户不存在则操作失败；
    if (res.empty())
    {
        throw BookstoreError(_T("Passwd: UserID does not exist."));
    }
    // 如果密码错误则操作失败；
    if (cur_passwd.has_value() && (std::get<1>(res[0])) != cur_passwd)
    {
        throw BookstoreError(_T("Passwd: Current password wrong."));
    }
    // 如果当前帐户权限等级为 {7} 则可以省略 [CurrentPassword]。
    if (login_stack_.back().second != 7 && !cur_passwd.has_value())
    {
        throw BookstoreError(_T("Passwd: Unauthorized."));
    }
    if (res.size() != 1)
    {
        throw BookstoreError(_T("Passwd: Duplicated userid.")); // should not happen.
    }

    user_db_.Delete(userid, res[0]);
    user_db_.Insert(userid, std::make_tuple(std::get<0>(res[0]), new_passwd, std::get<2>(res[0])));
}

// {3} useradd [UserID] [Password] [Privilege] [Username]
// 创建信息如指令格式所示的帐户。
void UserManager::Useradd(UserID userid, Password passwd, Privilege privilege, UserName username)
{
    if (login_stack_.back().second < 3)
    {
        throw BookstoreError(_T("Useradd: Unauthorized."));
    }
    // 如果待创建帐户的权限等级大于等于当前帐户权限等级则操作失败；
    if (login_stack_.back().second <= privilege)
    {
        throw BookstoreError(_T("Useradd: Cannot create higher privilege user."));
    }
    // 如果 [UserID] 与已注册帐户重复则操作失败。
    if (!user_db_.Find(userid).empty())
    {
        throw BookstoreError(_T("Useradd: Userid already used."));
    }
    user_db_.Insert(userid, std::make_tuple(username, passwd, privilege));
    if (privilege == 3)
    {
        elog_->AddEmployee(userid);
    }
}

// {7} delete [UserID]
// 删除指定帐户。
void UserManager::Delete(UserID userid)
{
    if (login_stack_.back().second < 7)
    {
        throw BookstoreError(_T("Delete: Unauthorized."));
    }
    auto res = user_db_.Find(userid);
    // 如果待删除帐户不存在则操作失败；
    if (res.size() == 0)
    {
        throw BookstoreError(_T("Delete: UserID does not exist."));
    }
    // 如果待删除帐户已登录则操作失败。
    for (auto &[i, _] : login_stack_)
    {
        if (i == userid)
        {
            throw BookstoreError(_T("Delete: UserID still logged in."));
        }
    }
    if (std::get<2>(res[0]) == 3)
    {
        elog_->DeleteEmployee(userid);
    }
    user_db_.Delete(userid, res[0]);
}

// 检查权限，验证当前用户权限是否达到 [required_privilege]。
bool UserManager::CheckPrivilege(Privilege required_privilege)
{
    return login_stack_.back().second >= required_privilege;
}

// 返回登录栈大小。
int UserManager::UserCount()
{
    return login_stack_.size();
}

UserID UserManager::GetNowUserID()
{
    return login_stack_.back().first;
}

UserID::UserID(const String &str) : String_Static<30>(str.c_str())
{
    for (auto &c : str)
    {
        if (!((_T('0') <= c && c <= _T('9')) || (_T('a') <= c && c <= _T('z') || (_T('A') <= c && c <= _T('Z'))) || c == _T('_')))
        {
            throw BookstoreError(_T("UserID: Invalid character"));
        }
    }
}

UserName::UserName(const String &str) : String_Static<30>(str.c_str())
{
}

Password::Password(const String &str) : String_Static<30>(str.c_str())
{
    for (auto &c : str)
    {
        if (!((_T('0') <= c && c <= _T('9')) || (_T('a') <= c && c <= _T('z') || (_T('A') <= c && c <= _T('Z'))) || c == _T('_')))
        {
            throw BookstoreError(_T("Password: Invalid character"));
        }
    }
}

Privilege::Privilege(int value)
{
    if (value == 0 || value == 1 || value == 3 || value == 7)
    {
        value_ = value;
    }
    else
    {
        throw BookstoreError(_T("Privilege: Invalid privilege."));
    }
}

Privilege::Privilege(const String &str)
{
    if (str.size() != 1)
    {
        throw BookstoreError(_T("Privilege: Length not 1."));
    }
    for (auto &c : str)
    {
        if (!((_T('0') <= c && c <= _T('9'))))
        {
            throw BookstoreError(_T("UserID: Invalid character"));
        }
    }
    int value;
    try
    {
        value = (stoll(str));
    }
    catch (...)
    {
        throw BookstoreError(_T("Privilege: Wrong."));
    }
    if (value == 1 || value == 3 || value == 7)
    {
        value_ = value;
    }
    else
    {
        throw BookstoreError(_T("Privilege: Invalid privilege."));
    }
}

bool Privilege::operator!=(Privilege rhs) const
{
    return value_ != rhs.value_;
}

bool Privilege::operator<=(Privilege rhs) const
{
    return value_ <= rhs.value_;
}

bool Privilege::operator<(Privilege rhs) const
{
    return value_ < rhs.value_;
}

bool Privilege::operator>=(Privilege rhs) const
{
    return value_ >= rhs.value_;
}

bool Privilege::operator==(Privilege rhs) const
{
    return value_ == rhs.value_;
}
