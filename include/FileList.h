// FileList.h: 列表的文件储存

#pragma once

#include <string>
#include <set>
#include <vector>
#include <fstream>
#include <filesystem>

template <typename T>
class FileSet : public std::set<T>
{
    std::fstream file_;
    std::string filename_;

public:
    FileSet(const std::string &filename);

    ~FileSet();
};

template <typename T>
inline FileSet<T>::FileSet(const std::string &filename) : filename_(filename)
{
    std::filesystem::path path(filename); // require C++ 17, support std::string and std::wstring.
    // try to open.
    file_.open(path, std::ios::in | std::ios::binary);
    // if not open, maybe not exist!
    if (!file_.is_open())
    {
        // create a new one.
        file_.open(path, std::ios::out | std::ios::binary);
        file_.close();
        file_.open(path, std::ios::in | std::ios::binary);
        return;
    }

    // 获取文件大小以判断
    file_.seekg(0, std::ios::end);
    long filesize = static_cast<long>(file_.tellg());
    file_.seekg(0, std::ios::beg);

    T i;
    auto count = filesize / sizeof(T);
    for (size_t t = 0; t < count; ++t)
    {
        file_.read(reinterpret_cast<char *>(&i), sizeof(T));
        (*this).insert(i);
    }
}

template <typename T>
inline FileSet<T>::~FileSet()
{
    file_.close();
    std::filesystem::path path(filename_);                                // require C++ 17, support std::string and std::wstring.
    file_.open(path, std::ios::out | std::ios::trunc | std::ios::binary); // throw the old one away!
    for (auto &i : (*this))
    {
        file_.write(reinterpret_cast<const char *>(&i), sizeof(T));
    }
    file_.close();
}

template <typename T>
class FileVector : public std::vector<T>
{
    std::fstream file_;
    std::string filename_;

public:
    FileVector(const std::string &filename);

    ~FileVector();
};

template <typename T>
inline FileVector<T>::FileVector(const std::string &filename) : filename_(filename)
{
    std::filesystem::path path(filename); // require C++ 17, support std::string and std::wstring.
    // try to open.
    file_.open(path, std::ios::in | std::ios::binary);
    // if not open, maybe not exist!
    if (!file_.is_open())
    {
        // create a new one.
        file_.open(path, std::ios::out | std::ios::binary);
        file_.close();
        file_.open(path, std::ios::in | std::ios::binary);
        return;
    }

    // 获取文件大小以判断
    file_.seekg(0, std::ios::end);
    long filesize = static_cast<long>(file_.tellg());
    file_.seekg(0, std::ios::beg);

    T i;
    auto count = filesize / sizeof(T);
    for (size_t t = 0; t < count; ++t)
    {
        file_.read(reinterpret_cast<char *>(&i), sizeof(T));
        (*this).push_back(i);
    }
}

template <typename T>
inline FileVector<T>::~FileVector()
{
    file_.close();
    std::filesystem::path path(filename_);                                // require C++ 17, support std::string and std::wstring.
    file_.open(path, std::ios::out | std::ios::trunc | std::ios::binary); // throw the old one away!
    for (auto &i : (*this))
    {
        file_.write(reinterpret_cast<const char *>(&i), sizeof(T));
    }
    file_.close();
}
