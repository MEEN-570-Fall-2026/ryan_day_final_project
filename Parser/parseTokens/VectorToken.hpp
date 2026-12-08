#ifndef VECTORTOKEN
#define VECTORTOKEN

#include "parseTokens/ParseToken.hpp"

class VectorToken : public ParseToken {
    public:
        VectorToken();
        TokenType get_type() const override;

    private:
        TokenType type = TokenType::Vector;
};

#endif