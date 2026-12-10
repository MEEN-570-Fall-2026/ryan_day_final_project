#include "Parser.hpp"
#include "parseTokens/ArgumentToken.hpp"
#include "parseTokens/MemberMethodToken.hpp"
#include "parseTokens/ObjectToken.hpp"
#include "parseTokens/ParseToken.hpp"
#include "parseTokens/StartToken.hpp"
#include "parseTokens/VariableToken.hpp"
#include "parseTokens/VectorToken.hpp"
#include "parseTokens/IndexToken.hpp"
#include <cctype>
#include <fstream>

Parser::Parser()
{
}

std::vector<ParseTree> Parser::parse_from_file(std::string filepath)
{
    std::ifstream file{filepath};
    if (!file) {
        throw std::runtime_error("Could not open file: " + filepath);
    }
    return parse(file);
}

std::vector<ParseTree> Parser::parse_from_string(std::string inputString)
{
    std::istringstream inputStream{inputString};
    return parse(inputStream);
}

std::vector<ParseTree> Parser::parse(std::istream& inputStream)
{
    std::vector<ParseTree> parseTrees;
    std::string statement;
    while (std::getline(inputStream, statement, ';'))
    {
        if (statement == "") continue;
        ParseNode* headNode = new ParseNode(new StartToken("StatementStart"), nullptr);
        ParseTree parseTree{headNode};
        std::istringstream statementStream{statement};
        parse_statement(headNode, statementStream);
        parseTrees.push_back(std::move(parseTree));
    }
    return parseTrees;
}

void Parser::parse_statement(ParseNode* parentNode, std::istream& statement)
{
    std::ostringstream tokenText;
    char character;
    while (statement.get(character))
    {
        if (character == '(')
        {
            parse_on_left_parentheses_delimiter(parentNode, statement, tokenText);
        }
        else if (character == ')')
        {
            parse_on_right_parentheses_delimiter(parentNode, statement, tokenText);
            return;
        }
        else if (character == '.')
        {
            parentNode = parse_on_dot_delimiter(parentNode, statement, tokenText);
        }
        else if (character == ',')
        {
            parse_on_comma_delimiter(parentNode, statement, tokenText);
        }
        else if (character == '=')
        {
            parse_on_equals_delimiter(parentNode, statement, tokenText);
        }
        else if (character == '[')
        {
            parse_on_open_square_bracket(parentNode, statement, tokenText);
        }
        else if (character == ']')
        {
            parse_on_close_square_bracket(parentNode, statement, tokenText);
            return;
        }
        else if (character != '\n' && character != ' ' && character != '\t') {
            tokenText << character;
        }
    }
    parse_on_end_of_statement(parentNode, statement, tokenText);
}

ParseNode* Parser::parse_on_dot_delimiter(ParseNode *parentNode, std::istream &inputStream, std::ostringstream &tokenText)
{
    const std::string previousToken = tokenText.str();
    const int nextChar = inputStream.peek();
    const bool previousIsDigit = !previousToken.empty() && std::isdigit(static_cast<unsigned char>(previousToken.front())) != 0;
    const bool nextIsDigit = nextChar != std::char_traits<char>::eof() && std::isdigit(static_cast<unsigned char>(nextChar)) != 0;
    if (!previousIsDigit && !nextIsDigit)
    {
        previousDelimiter = '.';
        std::string previousToken = tokenText.str();
        if (previousToken == "")
        {
            parentNode = parentNode->get_children().back().get();
            return parentNode;
        }
        parentNode->add_child(new VariableToken(previousToken));
        ParseNode* newNode = parentNode->get_children().back().get();
        parse_statement(newNode, inputStream);
        tokenText.str("");
    }
    else
    {
        tokenText << '.';
    }
    return parentNode;
}


void Parser::parse_on_comma_delimiter(ParseNode* parentNode, std::istream& inputStream, std::ostringstream& tokenText)
{
    if (tokenText.str() == "") return;
    parentNode->add_child(new ArgumentToken(tokenText.str()));
    tokenText.str("");
    previousDelimiter = ',';
}

void Parser::parse_on_left_parentheses_delimiter(ParseNode* parentNode, std::istream& inputStream, std::ostringstream& tokenText)
{
    ParseNode* callNode = nullptr;
    if (previousDelimiter == '.')
    {
        parentNode->add_child(new MemberMethodToken(tokenText.str()));
        parentNode->swap_positions_with_last_child();
        callNode = parentNode->get_parent();
    }
    else
    {
        parentNode->add_child(new ObjectToken(tokenText.str()));
        callNode = parentNode->get_children().back().get();
    }
    previousDelimiter = '(';
    parse_statement(callNode, inputStream);
    tokenText.str("");
}

void Parser::parse_on_equals_delimiter(ParseNode* parentNode, std::istream& inputStream, std::ostringstream& tokenText)
{
    parentNode->add_child(new VariableToken(tokenText.str()));
    ParseNode* newNode = parentNode->get_children().back().get();
    previousDelimiter = '=';
    parse_statement(newNode, inputStream);
    tokenText.str("");
}

void Parser::parse_on_right_parentheses_delimiter(ParseNode *parentNode, std::istream &inputStream, std::ostringstream &tokenText)
{
    if (tokenText.str() == "")
    {
        return;
    }
    parentNode->add_child(new ArgumentToken(tokenText.str()));
    previousDelimiter = ')';
}

void Parser::parse_on_end_of_statement(ParseNode *parentNode, std::istream &inputStream, std::ostringstream &tokenText)
{
    if (tokenText.str() == "")
    {
        return;
    }
    parentNode->add_child(new ArgumentToken(tokenText.str()));
}

void Parser::parse_on_open_square_bracket(ParseNode* parentNode, std::istream& inputStream, std::ostringstream& tokenText)
{
    const std::string precedingToken = tokenText.str();
    tokenText.str("");
    tokenText.clear();
    if (!precedingToken.empty())
    {
        parentNode->add_child(new IndexToken(precedingToken));
        ParseNode* indexNode = parentNode->get_children().back().get();
        parse_statement(indexNode, inputStream);
        return;
    }
    parentNode->add_child(new VectorToken());
    ParseNode* vectorNode = parentNode->get_children().back().get();
    parse_statement(vectorNode, inputStream);
}

void Parser::parse_on_close_square_bracket(ParseNode* parentNode, std::istream& inputStream, std::ostringstream& tokenText)
{
    if (!tokenText.str().empty())
    {
        parentNode->add_child(new ArgumentToken(tokenText.str()));
        tokenText.str("");
        tokenText.clear();
    }
}

