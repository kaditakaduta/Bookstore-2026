// Error.cpp: 异常 实现文件

#include "Error.h"

BookstoreError::BookstoreError(String &&message) : runtime_error(""), message_(std::move(message)) {}

const String &BookstoreError::message() const noexcept
{
    return message_;
}
