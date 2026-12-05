#include <stdexcept>
#include <string>

class OverlappingConstraintException : public std::runtime_error {
    public:
        explicit OverlappingConstraintException(const std::string& message): std::runtime_error(message) {}
};