// FileMap.h: 查询数据库类

#pragma once

#include <algorithm>
#include <array>
#include <fstream>
#include <filesystem>
#include <map>
#include <vector>

#include "StringStatic.h"

// Map [KeyType] to [ValueMap] using a file. (Template)
template <typename KeyType, typename ValueType, int TableCount = 128>
class FileMap
{
    std::fstream file_;   // the filestream.
    using FilePtr = long; // the offset in filestream.

    // Constants.
    static constexpr int TABLE_COUNT = TableCount;  // The count of hash tables.
    static constexpr int INDEX_PER_TABLE_MAX = 512; // The max size of an index table.
    static constexpr int BLOCK_MAX_SIZE = 256;      // The max size of a block.
    static constexpr int SEPARATE_BOUNDARY = 16;    // The boundary of separating blocks.

    // The structure of an index table.
    struct Index_Static
    {
        int size_;
        KeyType keys_[INDEX_PER_TABLE_MAX];
        FilePtr ptrs_[INDEX_PER_TABLE_MAX];
    };

    // The structure of a block.
    struct Block_Static
    {
        int size_;
        std::pair<KeyType, ValueType> entries_[BLOCK_MAX_SIZE];
    };

    // Index of tables.
    std::array<std::multimap<KeyType, FilePtr>, TABLE_COUNT> tables_;

    // Hash [key].
    int HashKey(const KeyType &key);

    // Read the Index from the file.
    void ReadIndex();
    // Write the index to the file.
    void WriteIndex();

    // Read the block starting from [p] from the file.
    Block_Static ReadBlock(FilePtr p);

    // Write the [block] starting from [p] to the file.
    void WriteBlock(const Block_Static &block, FilePtr p);

    // create space for a new block at the end of the file.
    FilePtr AllocateBlock();

    // Create space for the index of tables.
    void Initialize();

    FilePtr GetFileEnd();

public:
    // Open a FileMap named [name].
    explicit FileMap(const std::string &name);

    // Close the FileMap.
    ~FileMap();

    // Insert {[key], [value]} to the FileMap.
    void Insert(const KeyType &key, ValueType value);

    // Delete {[key], [value]} from the FileMap.
    void Delete(const KeyType &key, ValueType value);

    // Find [key] in the FileMap and return a vector containing values.
    std::vector<ValueType> Find(const KeyType &key);
};

// 以下是实现

template <typename KeyType, typename ValueType, int TableCount>
void FileMap<KeyType, ValueType, TableCount>::ReadIndex()
{
    // start of the file.
    file_.seekg(0);
    // read index of every table.
    for (int t = 0; t < TABLE_COUNT; ++t)
    {
        // read the size of the index.
        int sz = 0;
        file_.read(reinterpret_cast<char *>(&sz), sizeof(sz));
        // read every index. only sz instead of the whole Index_Static, faster.
        for (int i = 0; i < sz; ++i)
        {
            KeyType k;
            FilePtr ptr;
            file_.read(reinterpret_cast<char *>(&k), sizeof(k));
            file_.read(reinterpret_cast<char *>(&ptr), sizeof(ptr));
            tables_[t].insert({k, ptr});
        }
    }
}

template <typename KeyType, typename ValueType, int TableCount>
void FileMap<KeyType, ValueType, TableCount>::WriteIndex()
{
    // start of the file.
    file_.seekp(0);
    // write index of every table.
    for (int t = 0; t < TABLE_COUNT; ++t)
    {
        // check and write the size of the index.
        int sz = static_cast<int>(tables_[t].size());
        if (sz > INDEX_PER_TABLE_MAX)
        {
            throw BookstoreError("Index overflow!");
        }
        file_.write(reinterpret_cast<const char *>(&sz), sizeof(sz));
        // write every index. only sz instead of the whole Index_Static, faster.
        for (auto &i : tables_[t])
        {
            file_.write(reinterpret_cast<const char *>(&i.first), sizeof(i.first));
            file_.write(reinterpret_cast<const char *>(&i.second), sizeof(i.second));
        }
    }
}

template <typename KeyType, typename ValueType, int TableCount>
typename FileMap<KeyType, ValueType, TableCount>::Block_Static FileMap<KeyType, ValueType, TableCount>::ReadBlock(FilePtr p)
{
    // goto the beginning of the block.
    file_.seekg(p);
    // read the Block_Static. only useful part is read in.
    Block_Static b;
    file_.read(reinterpret_cast<char *>(&b.size_), sizeof(b.size_));
    file_.read(reinterpret_cast<char *>(b.entries_), sizeof(std::pair<KeyType, ValueType>) * b.size_);
    return b;
}

template <typename KeyType, typename ValueType, int TableCount>
void FileMap<KeyType, ValueType, TableCount>::WriteBlock(const Block_Static &block, FilePtr p)
{
    // goto the beginning of the block.
    if (block.size_ > BLOCK_MAX_SIZE)
    {
        throw BookstoreError("Block overflow!");
    }
    file_.seekp(p);
    // read the Block_Static. only useful part is written out.
    file_.write(reinterpret_cast<const char *>(&block.size_), sizeof(block.size_));
    file_.write(reinterpret_cast<const char *>(block.entries_), sizeof(std::pair<KeyType, ValueType>) * block.size_);
}

template <typename KeyType, typename ValueType, int TableCount>
void FileMap<KeyType, ValueType, TableCount>::Initialize()
{
    // create space for the index of tables.
    char zero = 0;
    file_.seekp(sizeof(Index_Static) * TABLE_COUNT - 1);
    file_.write(&zero, 1);
}

template <typename KeyType, typename ValueType, int TableCount>
typename FileMap<KeyType, ValueType, TableCount>::FilePtr FileMap<KeyType, ValueType, TableCount>::GetFileEnd()
{
    // get where the end of the file is.
    file_.seekp(0, std::ios::end);
    return static_cast<FilePtr>(file_.tellp());
}

template <typename KeyType, typename ValueType, int TableCount>
typename FileMap<KeyType, ValueType, TableCount>::FilePtr FileMap<KeyType, ValueType, TableCount>::AllocateBlock()
{
    FilePtr off = GetFileEnd();
    // create space for a new Block_Static.
    file_.seekp(off + static_cast<FilePtr>(sizeof(Block_Static)) - 1);
    char zero = 0;
    file_.write(&zero, 1);
    return off;
}

template <typename KeyType, typename ValueType, int TableCount>
FileMap<KeyType, ValueType, TableCount>::FileMap(const std::string &name)
{
    std::filesystem::path path(name); // require C++ 17, support std::string and std::wstring.
    // try to open.
    file_.open(path, std::ios::in | std::ios::out | std::ios::binary);
    // if not open, maybe not exist!
    if (!file_.is_open())
    {
        // create a new one.
        file_.open(path, std::ios::out | std::ios::binary);
        Initialize();
        file_.close();
        file_.open(path, std::ios::in | std::ios::out | std::ios::binary);
        return;
    }
    ReadIndex();
}

template <typename KeyType, typename ValueType, int TableCount>
FileMap<KeyType, ValueType, TableCount>::~FileMap()
{
    // write the index and close.
    WriteIndex();
    file_.close();
}

// the insert function.
template <typename KeyType, typename ValueType, int TableCount>
void FileMap<KeyType, ValueType, TableCount>::Insert(const KeyType &key, ValueType value)
{
    // pick the matching table using hash.
    auto &index_ = tables_[HashKey(key)];

    // if not found, create one.
    if (index_.empty())
    {
        Block_Static b;
        b.entries_[0] = {key, value};
        b.size_ = 1;
        FilePtr off = AllocateBlock();
        WriteBlock(b, off);
        index_.insert({key, off});
        return;
    }

    // try to locate block.
    auto p = index_.upper_bound(key);
    if (p != index_.begin())
    {
        --p;
    }

    // read the block.
    auto block1 = ReadBlock(p->second);

    // If block1 full:
    if (block1.size_ == BLOCK_MAX_SIZE)
    {
        // Separate the full block to two parts. try to separate same key in same block.
        int mid = block1.size_ / 2;
        while (mid > SEPARATE_BOUNDARY && block1.entries_[mid - 1].first == block1.entries_[mid].first)
        {
            --mid;
        }
        if (mid == SEPARATE_BOUNDARY)
        {
            mid = block1.size_ / 2;
            while (mid < BLOCK_MAX_SIZE - SEPARATE_BOUNDARY && block1.entries_[mid - 1].first == block1.entries_[mid].first)
            {
                ++mid;
            }
            if (mid == BLOCK_MAX_SIZE - SEPARATE_BOUNDARY)
            {
                mid = block1.size_ / 2;
            }
        }
        // Separate.
        Block_Static block2;
        block2.size_ = block1.size_ - mid;
        for (int i = 0; i < block2.size_; ++i)
        {
            block2.entries_[i] = block1.entries_[mid + i];
        }
        block1.size_ = mid;

        // Insert {key, value}.
        // choose whether to insert to block1 or block2
        Block_Static *target = (std::make_pair(key, value) < block2.entries_[0]) ? &block1 : &block2;
        // locate the first key larger than this key.
        auto pos = std::lower_bound(target->entries_, target->entries_ + target->size_, std::make_pair(key, value)) - target->entries_;
        // move the following entries and create space.
        for (int i = target->size_; i > pos; --i)
        {
            target->entries_[i] = target->entries_[i - 1];
        }
        // insert.
        target->entries_[pos] = {key, value};
        ++target->size_;

        // Write block1 to where it was.
        FilePtr off = p->second;
        if (!(p->first == block1.entries_[0].first))
        {
            index_.erase(p);
            index_.insert({block1.entries_[0].first, off});
        }
        WriteBlock(block1, off);

        // Write block2 to the end of the file.
        FilePtr newOff = AllocateBlock();
        index_.insert({block2.entries_[0].first, newOff});
        WriteBlock(block2, newOff);
    }
    // block1 not full: just insert.
    else
    {
        // Insert {key, value}.
        Block_Static *target = &block1;
        // locate the first key larger than this key.
        auto pos = std::lower_bound(target->entries_, target->entries_ + target->size_, std::make_pair(key, value)) - target->entries_;
        // move the following entries and create space.
        for (int i = target->size_; i > pos; --i)
        {
            target->entries_[i] = target->entries_[i - 1];
        }
        // insert.
        target->entries_[pos] = {key, value};
        ++target->size_;

        // Write block1 to where it was.
        FilePtr off = p->second;
        if (!(p->first == block1.entries_[0].first))
        {
            index_.erase(p);
            index_.insert({block1.entries_[0].first, off});
        }
        WriteBlock(block1, off);
    }
}

// the delete function.
template <typename KeyType, typename ValueType, int TableCount>
void FileMap<KeyType, ValueType, TableCount>::Delete(const KeyType &key, ValueType value)
{
    // pick the matching table using hash.
    auto &index_ = tables_[HashKey(key)];

    // if not found, then none.
    if (index_.empty())
        return;

    // locate the block.
    auto p = index_.lower_bound(key);
    if (p != index_.begin())
    {
        --p;
    }

    // visit all blocks containing key.
    while (p != index_.end() && p->first <= key)
    {
        // read the block.
        auto block1 = ReadBlock(p->second);

        // locate the first key same or larger than this key.
        auto pos = std::lower_bound(block1.entries_, block1.entries_ + block1.size_, std::make_pair(key, value)) - block1.entries_;
        // mark if the block changes.
        bool changed = false;
        // visit every matched key.
        while (pos < block1.size_ && block1.entries_[pos].first == key)
        {
            // if value meets
            if (block1.entries_[pos].second == value)
            {
                // move those entries behind to delete it! (can be faster)
                for (auto i = pos; i + 1 < block1.size_; ++i)
                {
                    block1.entries_[i] = block1.entries_[i + 1];
                }
                --block1.size_;
                changed = true;
                break;
            }
            else
            {
                ++pos;
            }
        }

        // delete the block if empty!
        if (block1.size_ == 0)
        {
            p = index_.erase(p);
            return;
        }

        // if changed, write to file.
        if (changed)
        {
            FilePtr pn = p->second;
            // if the first key changed, update index.
            if (!(p->first == block1.entries_[0].first))
            {
                p = index_.erase(p); // this does the same as ++p!
                index_.insert({block1.entries_[0].first, pn});
            }
            else
            {
                ++p;
            }
            WriteBlock(block1, pn);
            break;
        }
        else
        {
            ++p;
        }
    }
}

// the find function.
template <typename KeyType, typename ValueType, int TableCount>
std::vector<ValueType> FileMap<KeyType, ValueType, TableCount>::Find(const KeyType &key)
{
    std::vector<ValueType> res;
    res.reserve(BLOCK_MAX_SIZE / 4);

    // pick the matching table using hash.
    auto &index_ = tables_[HashKey(key)];

    // if not found, then none.
    if (index_.empty())
    {
        return res;
    }

    // locate the block.
    auto p = index_.lower_bound(key);
    if (p != index_.begin())
    {
        --p;
    }

    // visit all blocks containing key.
    while (p != index_.end() && p->first <= key)
    {
        // read the block.
        auto block1 = ReadBlock(p->second);

        // locate the first key same or larger than this key.
        auto cmp = [](const std::pair<KeyType, ValueType> &e, const KeyType &k)
        { return e.first < k; };

        int pos = static_cast<int>(std::lower_bound(block1.entries_, block1.entries_ + block1.size_, key, cmp) - block1.entries_);

        // visit every matched key.
        while (pos < block1.size_ && block1.entries_[pos].first == key)
        {
            // record the value.
            res.push_back(block1.entries_[pos].second);
            ++pos;
        }
        ++p;
    }

    // remember to sort it.
    std::sort(res.begin(), res.end());
    return res;
}

// the hash function. (try to use FNV-1a, ref: https://blog.csdn.net/jiayanhui2877/article/details/12090575)
template <typename KeyType, typename ValueType, int TableCount>
int FileMap<KeyType, ValueType, TableCount>::HashKey(const KeyType &key)
{
    unsigned int h = 2166136261u;
    for (size_t i = 0; i < std::strlen(key.value_); ++i)
    {
        h ^= static_cast<unsigned int>(key.value_[i]);
        h *= 16777619u;
    }
    return static_cast<int>(h % TABLE_COUNT);
}
