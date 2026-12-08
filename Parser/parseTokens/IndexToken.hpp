#ifndef INDEXTOKEN
#define INDEXTOKEN

#include "parseTokens/ParseToken.hpp"

class IndexToken : public ParseToken {
    public:
        using ParseToken::ParseToken;
        TokenType get_type() const override;

    private:
        TokenType type = TokenType::Index;
};

#endif