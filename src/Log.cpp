#include "Log.h"

#include <filesystem>

Log::Log(const String &name)
{
    std::filesystem::path path(name); // require C++ 17, support std::string and std::wstring.
    // try to open.
    file_.open(path, std::ios::in | std::ios::out);
    // if not open, maybe not exist!
    if (!file_.is_open())
    {
        // create a new one.
        file_.open(path, std::ios::out);
        file_ << _T("[Note]\tLog Initialized.\n");
        file_.close();
        file_.open(path, std::ios::in | std::ios::out);
    }
    file_.seekp(0, std::ios::end);
    file_ << _T("[Note]\tStarted.\n");
}

Log::~Log()
{
    file_.close();
}

void Log::InsertCmd(const UserID &userid, const String &cmd)
{
    if (Strlen(userid.value_) == 0)
    {
        file_ << _T("[Note]\t<guest>\t") << cmd << _T("\n");
    }
    file_ << _T("[Note]\t") << userid << _T("\t") << cmd << _T("\n");
}

void Log::InsertErr(const String &err)
{
    file_ << _T("[Error]\t") << err << _T("\n");
}

void Log::print()
{
    file_.seekg(0);
    String s;
    while (getline(file_, s))
    {
        consoleout << s << _T("\n");
    }
}

EmployeeLog::EmployeeLog() : employeelog_(_T("emplolog.dat")), employeelst_(_T("emplolst.dat"))
{
}

void EmployeeLog::AddEmployee(const UserID &userid)
{
    employeelst_.Insert(_T("1"), std::make_pair(userid, true));
}

void EmployeeLog::DeleteEmployee(const UserID &userid)
{
    employeelst_.Delete(_T("1"), std::make_pair(userid, true));
    employeelst_.Insert(_T("1"), std::make_pair(userid, false));
}

void EmployeeLog::Insert(const UserID &userid, const String &cmd)
{
    employeelog_.Insert(userid, String_Static<200>(cmd.substr(0, 200).c_str()));
}

void EmployeeLog::Show()
{
    auto list = employeelst_.Find(_T("1"));
    for (auto &p : list)
    {
        auto wklist = employeelog_.Find(p.first);
        consoleout << _T("Name:") << p.first << _T("\t") << (p.second ? _T("\t") : _T("Deleted\t")) << _T("ActCount:") << wklist.size() << _T("\n");
        consoleout << _T("Successful acts listed below:\n");
        for (auto &t : wklist)
        {
            consoleout << t << "\n";
        }
    }
}

FinanceLog::FinanceLog() : finance_log_(_T("finnclog.dat"))
{
    // 从 count 对应的条目中取出计数器。
    auto reccnt = finance_log_.Find(_T("count"));
    if (reccnt.empty())
    {
        cnt_ = 0;
    }
    else
    {
        cnt_ = static_cast<unsigned long long>(std::get<2>(reccnt[0])) / 100;
    }
}

FinanceLog::~FinanceLog()
{
    // 写入计数器。
    auto reccnt = finance_log_.Find(_T("count"));
    if (!reccnt.empty())
    {
        finance_log_.Delete(_T("count"), reccnt[0]);
    }
    finance_log_.Insert(_T("count"), std::make_tuple(UserID(), 0, Money(ToString(cnt_).c_str()), ISBN(), Quantity()));
}

void FinanceLog::Spend(const Money &money_spent, const UserID &userid, const ISBN &isbn, const Quantity &quantity)
{
    finance_log_.Insert((ToString(++cnt_).c_str()), std::make_tuple(userid, 0, money_spent, isbn, quantity));
}

void FinanceLog::Earn(const Money &money_earned, const UserID &userid, const ISBN &isbn, const Quantity &quantity)
{
    finance_log_.Insert((ToString(++cnt_).c_str()), std::make_tuple(userid, 1, money_earned, isbn, quantity));
}

void FinanceLog::Check()
{
    consoleout << _T("Totally ") << cnt_ << _T(" trades.\n");
    consoleout << _T("Details below:\n");
    consoleout << _T("UserID\tType\tMoney\tISBN\tQuantity\n");
    for (int i = 1; i <= cnt_; ++i)
    {
        auto f = finance_log_.Find(ToString(i).c_str())[0];
        consoleout << std::get<0>(f) << _T("\t") << (std::get<1>(f) ? _T("Import\t") : _T("Buy\t")) << std::get<2>(f) << _T("\t") << std::get<3>(f) << _T("\t") << std::get<4>(f) << _T("\n");
    }
}
