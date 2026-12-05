#include <stdexcept>
#include <string>

class UnboundedPointException : public std::runtime_error {
    public:
        explicit UnboundedPointException(const std::string& message): std::runtime_error(message) {}
};