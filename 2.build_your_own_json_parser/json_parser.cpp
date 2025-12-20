// parsing is broken up ibto 2 stages: lexical analysis and syntactic analysis
// Lexical analysis is the process of dividing a sequence of characters into meaningful chunks, called tokens
// Syntactic analysis (which is also sometimes referred to as parsing) is the process of analysing the list of tokens to match it to a formal grammar.
// Lexical tokenization is conversion of a text into (semantically or syntactically) meaningful lexical tokens belonging to categories defined by a "lexer" program.

// step 1
// check if valid json or invalid json (report which is which)
// 0 for valid , 1 for invalid
//  ./out/jsonp ./tests/step1/invalid.json ; echo $?     ||| use this cammand to check exit codes or use run.sh

#include <iostream>
#include <fstream>
#include <stack>
#include <string>
using namespace std;

enum TokenType
{
    OPEN_CURLY,
    CLOSE_CURLY,
    OPEN_SQ,
    CLOSE_SQ,
    NUMBER,
    BOOLEAN,
    STRING,
    COLON,
    COMMA,
    END,
    ERROR,
    NULL_VALUE
};

struct Token
{
    TokenType type;
    string value;
    long n;
    bool b;
};

class Lexer
{
    int pos;
    string text;

public:
    Lexer(string input)
    {
        text = input;
        pos = 0;
    }
    void skipWhiteSpace()
    {
        while (pos < text.size() && isspace(text[pos]))
            pos++;
    }

    Token getNextToken()
    {
        skipWhiteSpace();

        if (pos >= text.size())
        {
            return {END, ""};
        }
        char c = text[pos];
        if (c == '{')
        {
            pos++;
            return {OPEN_CURLY, "{"};
        }
        if (c == '}')
        {
            pos++;
            return {CLOSE_CURLY, "}"};
        }
        if (c == ':')
        {
            pos++;
            return {COLON, ":"};
        }
        if (c == ',')
        {
            pos++;
            return {COMMA, ","};
        }
        if (c == '"')
        {
            pos++;
            string result;
            while (pos < text.size() && text[pos] != '"')
            {
                result += text[pos];
                pos++;
            }
            pos++; // skip closing quote
            return {STRING, result};
        }
        if (isdigit(c))
        {
            long num = 0;
            while (pos < text.size() && isdigit(text[pos]))
            {
                num = num * 10 + (text[pos] - '0');
                pos++;
            }
            return {NUMBER, "", num};
        }
        // true
        if (text.compare(pos, 4, "true") == 0)
        {
            pos += 4;
            return {BOOLEAN, "true"};
        }

        // false
        if (text.compare(pos, 5, "false") == 0)
        {
            pos += 5;
            return {BOOLEAN, "false"};
        }
        // null
        if (text.compare(pos, 4, "null") == 0)
        {
            pos += 4;
            return {NULL_VALUE, "null"};
        }

        return {ERROR, string("Unexpected character: ") + c};
    }
};

class Parser
{

    Lexer lexer;
    Token token;

public:
    Parser(Lexer l) : lexer(l)
    {
        token = lexer.getNextToken();
    }

    void eat(TokenType type)
    {
        if (token.type == ERROR)
        {
            cerr << "This is an Invalid json ! Lexer error: " << token.value << endl;
            exit(1);
        }
        if (token.type == type)
        {
            token = lexer.getNextToken();
        }
        else
        {
            cout << token.type << endl;
            cerr << "This is a invalid json! (from parser's eat)" << endl;
            exit(1);
        }
    }
    void parsePair()
    {
        eat(STRING);
        eat(COLON);
        if (token.type == NUMBER)
        {
            eat(NUMBER);
            return;
        }
        if (token.type == BOOLEAN)
        {
            eat(BOOLEAN);
            return;
        }

        if (token.type == NULL_VALUE)
        {
            eat(NULL_VALUE);
            return;
        }

        eat(STRING);
    }

    bool startParsing()
    {
        eat(OPEN_CURLY);

        // EMPTY OBJECT CASE: {}
        if (token.type == CLOSE_CURLY)
        {
            eat(CLOSE_CURLY);

            if (token.type != END)
            {
                cerr << "Something after empty {}" << endl;
                return false;
            }

            // cout << "This is a valid json!" << endl;
            return true;
        }

        // NON-EMPTY OBJECT
        parsePair();

        while (token.type == COMMA)
        {
            eat(COMMA);
            parsePair();
        }

        eat(CLOSE_CURLY);

        if (token.type != END)
        {
            cerr << "Something after ending }" << endl;
            return false;
        }

        // cout << "This is a valid json!" << endl;
        return true;
    }
};

int main(int argc, char *argv[])
{
    for (int i = 1; i < argc; i++)
    {
        string arg = argv[i];

        ifstream file(arg, ios::binary);
        if (!file.is_open())
        {
            cerr << "Error opening file" << endl;
        }

        string line;
        string json;
        while (getline(file, line))
        {
            json += line;
        }

        if (json.empty())
        {
            cerr << "This is an invalid json! (from empty json file)" << endl;
            return 1;
        }

        Lexer lex_obj(json);
        Parser par_obj(lex_obj);

        if (!par_obj.startParsing())
        {
            cout << "This is an invalid json" << endl;
            return 1;
        }
        else
        {
            cout << "This is a valid json" << endl;
            return 0;
        }
    }
    return 0;
}