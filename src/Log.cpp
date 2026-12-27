// Log.cpp: 日志 实现文件

#include "Log.h"

#include <filesystem>
#include <iostream>
#include <iomanip>
#include <sstream>

Log::Log(const std::string &name) : filename_(name)
{
    std::filesystem::path path(name); // require C++ 17, support std::string and std::wstring.
    // try to open.
    file_.open(path, std::ios::in | std::ios::out);
    // if not open, maybe not exist!
    if (!file_.is_open())
    {
        // create a new one.
        file_.open(path, std::ios::out);
        file_ << "[Note]\tLog Initialized.\n";
        file_.close();
        file_.open(path, std::ios::in | std::ios::out);
    }
    file_.seekp(0, std::ios::end);
    file_ << "[Note]\tStarted.\n";
}

Log::~Log()
{
    file_.close();
}

void Log::InsertCmd(const UserID &userid, const std::string &cmd)
{
    if (std::strlen(userid.value_) == 0)
    {
        file_ << "[Note]\t<guest>\t" << cmd << "\n";
    }
    else
    {
        file_ << "[Note]\t" << userid << "\t" << cmd << "\n";
    }
}

void Log::InsertErr(const std::string &err)
{
    file_ << "[Error]\t" << err << "\n";
}

void Log::print()
{
    file_.flush();
    file_.clear();
    file_.seekg(0);
    std::string s;
    while (getline(file_, s))
    {
        std::cout << s << "\n";
    }
    file_.clear();
    file_.seekp(0, std::ios::end);
}

std::string Log::GetContent()
{
    file_.flush();
    std::ifstream in(filename_, std::ios::in);
    std::ostringstream oss;
    std::string line;
    while (std::getline(in, line))
    {
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }
        oss << line << "\r\n";
    }
    return oss.str();
}

EmployeeLog::EmployeeLog() : employeelog_("emplolog.dat"), employeelst_("emplolst.dat")
{
}

void EmployeeLog::AddEmployee(const UserID &userid)
{
    employeelst_.insert(std::make_pair(userid, true));
}

void EmployeeLog::DeleteEmployee(const UserID &userid)
{
    employeelst_.erase(std::make_pair(userid, true));
    employeelst_.insert(std::make_pair(userid, false));
}

void EmployeeLog::Insert(const UserID &userid, const std::string &cmd)
{
    employeelog_.Insert(userid, String_Static<200>(cmd.substr(0, 200).c_str()));
}

void EmployeeLog::Show()
{
    for (auto &p : employeelst_)
    {
        auto wklist = employeelog_.Find(p.first);
        std::cout << "Name:" << p.first << "\t" << (p.second ? "\t" : "Deleted\t") << "ActCount:" << wklist.size() << "\n";
        std::cout << "Successful acts listed below:\n";
        for (auto &t : wklist)
        {
            std::cout << t << "\n";
        }
    }
}

FinanceLog::FinanceLog() : finance_log_("finnclog.dat"), isbnlist_("flogisbn.dat")
{
}

void FinanceLog::Spend(const ISBN &isbn, const Money &money_spent, const Quantity &quantity)
{
    auto res = finance_log_.Find(isbn);
    if (res.empty())
    {
        isbnlist_.insert(isbn);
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
        isbnlist_.insert(isbn);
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
    std::cout << "=============================================== Finance Report ===============================================\n";
    std::cout << std::setw(20) << "ISBN" << std::setw(15) << "Import Price"
              << std::setw(15) << "Import Quant." << std::setw(15) << "Sell Price"
              << std::setw(15) << "Sell Quant." << std::setw(15) << "Profit"
              << std::setw(15) << "Storage" << "\n";
    for (auto &isbn : isbnlist_)
    {
        auto res = finance_log_.Find(isbn)[0];
        Money spent = std::get<0>(res), earned = std::get<2>(res);
        Quantity in = std::get<1>(res), out = std::get<3>(res);
        std::cout << std::setw(20) << isbn
                  << std::setw(15) << spent
                  << std::setw(15) << in
                  << std::setw(15) << earned
                  << std::setw(15) << out;
        if (earned < spent)
        {
            std::cout << std::setw(15) << "-" + std::to_string(spent - earned);
        }
        else
        {
            std::cout << std::setw(15) << "+" + std::to_string(earned - spent);
        }
        std::cout << std::setw(15) << in - out << "\n";
    }
}
