// Error.cpp: 异常 实现文件

#include "Error.h"

BookstoreError::BookstoreError(std::string &&message) : runtime_error(""), message_(std::move(message)) {}

const std::string &BookstoreError::message() const noexcept
{
    return message_;
}
