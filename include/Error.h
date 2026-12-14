// Error.h: 异常

#pragma once

#include <stdexcept>
#include "WideChar.h"

class BookstoreError : public std::runtime_error
{
public:
    explicit BookstoreError(String &&message);

    const String &message() const noexcept;

private:
    String message_;
};
