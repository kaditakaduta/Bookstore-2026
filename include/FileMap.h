// FileMap.h: 查询数据库类

#pragma once

#include <algorithm>
#include <array>
#include <fstream>
#include <filesystem>
#include <map>
#include <vector>

#include "String.h"

// Map [KeyType] to [ValueMap] using a file. (Template)
template <typename KeyType, typename ValueType>
class FileMap
{
    std::fstream file_;   // the filestream.
    using FilePtr = long; // the offset in filestream.

    // Constants.
    static constexpr int TABLE_COUNT = 128;         // The count of hash tables.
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
    explicit FileMap(const String &name);

    // Close the FileMap.
    ~FileMap();

    // Insert {[key], [value]} to the FileMap.
    void Insert(const KeyType &key, ValueType value);

    // Delete {[key], [value]} from the FileMap.
    void Delete(const KeyType &key, ValueType value);

    // Find [key] in the FileMap and return a vector containing values.
    std::vector<ValueType> Find(const KeyType &key);
};