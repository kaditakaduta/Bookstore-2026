#include "Log.h"

#include <filesystem>
#include <iomanip>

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

FinanceLog::FinanceLog() : finance_log_(_T("finnclog.dat")), isbnlist_(_T("flogisbn.dat"))
{
}

void FinanceLog::Spend(const ISBN &isbn, const Money &money_spent, const Quantity &quantity)
{
    auto res = finance_log_.Find(isbn);
    if (res.empty())
    {
        isbnlist_.Insert(_T("1"), isbn);
        finance_log_.Insert(isbn, std::make_tuple(money_spent, quantity, Money(), Quantity()));
    }
    else
    {
        finance_log_.Delete(isbn, res[0]);
        std::get<0>(res[0]) += money_spent;
        std::get<1>(res[0]) += quantity;
        finance_log_.Insert(isbn, res[0]);
    }
}

void FinanceLog::Earn(const ISBN &isbn, const Money &money_earned, const Quantity &quantity)
{
    auto res = finance_log_.Find(isbn);
    if (res.empty())
    {
        isbnlist_.Insert(_T("1"), isbn);
        finance_log_.Insert(isbn, std::make_tuple(Money(), Quantity(), money_earned, quantity));
    }
    else
    {
        finance_log_.Delete(isbn, res[0]);
        std::get<2>(res[0]) += money_earned;
        std::get<3>(res[0]) += quantity;
        finance_log_.Insert(isbn, res[0]);
    }
}

void FinanceLog::Check()
{
    auto isbnlist = isbnlist_.Find(_T("1"));
    consoleout << _T("=============================================== Finance Report ===============================================\n");
    consoleout << std::setw(20) << _T("ISBN") << std::setw(15) << _T("Import Price")
               << std::setw(15) << _T("Import Quant.") << std::setw(15) << _T("Sell Price")
               << std::setw(15) << _T("Sell Quant.") << std::setw(15) << _T("Profit")
               << std::setw(15) << _T("Storage") << _T("\n");
    for (auto &isbn : isbnlist)
    {
        auto res = finance_log_.Find(isbn)[0];
        Money spent = std::get<0>(res), earned = std::get<2>(res);
        Quantity in = std::get<1>(res), out = std::get<3>(res);
        consoleout << std::setw(20) << isbn
                   << std::setw(15) << spent
                   << std::setw(15) << in
                   << std::setw(15) << earned
                   << std::setw(15) << out;
        if (earned < spent)
        {
            consoleout << std::setw(15) << _T("-") + ToString(spent - earned);
        }
        else
        {
            consoleout << std::setw(15) << _T("+") + ToString(earned - spent);
        }
        consoleout << std::setw(15) << in - out << _T("\n");
    }
}
