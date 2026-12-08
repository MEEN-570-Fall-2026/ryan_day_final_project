#include "VectorToken.hpp"

VectorToken::VectorToken()
    : ParseToken("")
{
}

ParseToken::TokenType VectorToken::get_type() const
{
    return TokenType::Vector;
}
