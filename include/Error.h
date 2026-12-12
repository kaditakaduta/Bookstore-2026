// Error.h: 异常

#include <stdexcept>
#include "Wchar.h"

class BookstoreError : public std::runtime_error
{
public:
    explicit BookstoreError(String &&message);

    const String &message() const noexcept;

private:
    String message_;
};
