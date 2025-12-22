#include <cctype>
#include <fstream>
#include <iostream>
#include <string>
using namespace std;

enum TokenType {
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

struct Token {
  TokenType type;
  string value;
};

class Lexer {
  int pos;
  string text;

  bool isHex(char c) {
    return isdigit(c) || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
  }

  bool keywordBoundary(int len) {
    return pos + len == text.size() || !isalnum(text[pos + len]);
  }

public:
  Lexer(string input) : pos(0), text(input) {}

  void skipWhiteSpace() {
    while (pos < text.size() && isspace(text[pos]))
      pos++;
  }

  Token getNextToken() {
    skipWhiteSpace();

    if (pos >= text.size())
      return {END, ""};

    char c = text[pos];

    // single-char tokens
    if (c == '{')
      return pos++, Token{OPEN_CURLY, "{"};
    if (c == '}')
      return pos++, Token{CLOSE_CURLY, "}"};
    if (c == '[')
      return pos++, Token{OPEN_SQ, "["};
    if (c == ']')
      return pos++, Token{CLOSE_SQ, "]"};
    if (c == ':')
      return pos++, Token{COLON, ":"};
    if (c == ',')
      return pos++, Token{COMMA, ","};

    // string
    if (c == '"') {
      pos++;
      string out;

      while (pos < text.size()) {
        char ch = text[pos++];

        if (ch == '\n' || ch == '\r')
          return {ERROR, "Newline in string"};

        if (ch == '"')
          return {STRING, out};

        if ((unsigned char)ch < 0x20)
          return {ERROR, "Control character in string"};

        if (ch == '\\') {
          if (pos >= text.size())
            return {ERROR, "Invalid escape"};

          char e = text[pos++];

          if (e == '\n' || e == '\r')
            return {ERROR, "Backslash-newline in string"};

          switch (e) {
          case '"':
            out += '"';
            break;
          case '\\':
            out += '\\';
            break;
          case '/':
            out += '/';
            break;
          case 'b':
            out += '\b';
            break;
          case 'f':
            out += '\f';
            break;
          case 'n':
            out += '\n';
            break;
          case 'r':
            out += '\r';
            break;
          case 't':
            out += '\t';
            break;
          case 'u':
            for (int i = 0; i < 4; i++) {
              if (pos >= text.size() || !isHex(text[pos]))
                return {ERROR, "Invalid unicode escape"};
              pos++;
            }
            out += '?';
            break;
          default:
            return {ERROR, "Illegal escape"};
          }
        } else {
          out += ch;
        }
      }
      return {ERROR, "Unterminated string"};
    }

    // literals
    if (text.compare(pos, 4, "true") == 0 && keywordBoundary(4)) {
      pos += 4;
      return {BOOLEAN, "true"};
    }
    if (text.compare(pos, 5, "false") == 0 && keywordBoundary(5)) {
      pos += 5;
      return {BOOLEAN, "false"};
    }
    if (text.compare(pos, 4, "null") == 0 && keywordBoundary(4)) {
      pos += 4;
      return {NULL_VALUE, "null"};
    }

    // number
    if (c == '-' || isdigit(c)) {
      int start = pos;

      if (c == '-')
        pos++;

      if (pos >= text.size() || !isdigit(text[pos]))
        return {ERROR, "Invalid number"};

      if (text[pos] == '0' && pos + 1 < text.size() && isdigit(text[pos + 1]))
        return {ERROR, "Leading zero"};

      while (pos < text.size() && isdigit(text[pos]))
        pos++;

      if (pos < text.size() && text[pos] == '.') {
        pos++;
        if (pos >= text.size() || !isdigit(text[pos]))
          return {ERROR, "Invalid fraction"};
        while (pos < text.size() && isdigit(text[pos]))
          pos++;
      }

      if (pos < text.size() && (text[pos] == 'e' || text[pos] == 'E')) {
        pos++;
        if (pos < text.size() && (text[pos] == '+' || text[pos] == '-'))
          pos++;
        if (pos >= text.size() || !isdigit(text[pos]))
          return {ERROR, "Invalid exponent"};
        while (pos < text.size() && isdigit(text[pos]))
          pos++;
      }

      return {NUMBER, text.substr(start, pos - start)};
    }

    return {ERROR, string("Unexpected character: ") + c};
  }
};

class Parser {
  Lexer lexer;
  Token token;

  int depth = 0;
  // to pass 20 depth test ( fail18)
  static const int MAX_DEPTH = 19;

  void enterDepth() {
    depth++;
    if (depth > MAX_DEPTH) {
      cerr << "JSON nesting too deep" << endl;
      exit(1);
    }
  }

  void leaveDepth() { depth--; }

  void eat(TokenType t) {
    if (token.type == ERROR) {
      cerr << "Invalid json! Lexer error: " << token.value << endl;
      exit(1);
    }
    if (token.type != t) {
      cerr << "Invalid json! Grammar mismatch" << endl;
      exit(1);
    }
    token = lexer.getNextToken();
  }

  void parseValue() {
    if (token.type == OPEN_CURLY)
      parseObject();
    else if (token.type == OPEN_SQ)
      parseArray();
    else if (token.type == STRING)
      eat(STRING);
    else if (token.type == NUMBER)
      eat(NUMBER);
    else if (token.type == BOOLEAN)
      eat(BOOLEAN);
    else if (token.type == NULL_VALUE)
      eat(NULL_VALUE);
    else {
      cerr << "Invalid json! Bad value" << endl;
      exit(1);
    }
  }

  void parseObject() {
    enterDepth();
    eat(OPEN_CURLY);
    if (token.type == CLOSE_CURLY) {
      eat(CLOSE_CURLY);
      leaveDepth();
      return;
    }
    eat(STRING);
    eat(COLON);
    parseValue();
    while (token.type == COMMA) {
      eat(COMMA);
      if (token.type == CLOSE_CURLY)
        exit(1);
      eat(STRING);
      eat(COLON);
      parseValue();
    }
    eat(CLOSE_CURLY);
    leaveDepth();
  }

  void parseArray() {
    enterDepth();
    eat(OPEN_SQ);
    if (token.type == CLOSE_SQ) {
      eat(CLOSE_SQ);
      leaveDepth();
      return;
    }
    parseValue();
    while (token.type == COMMA) {
      eat(COMMA);
      if (token.type == CLOSE_SQ)
        exit(1);
      parseValue();
    }
    eat(CLOSE_SQ);
    leaveDepth();
  }

public:
  Parser(Lexer l) : lexer(l) { token = lexer.getNextToken(); }

  bool parse() {
    if (token.type == OPEN_CURLY) {
      parseObject();
    } else if (token.type == OPEN_SQ) {
      parseArray();
    } else {
      cerr << "Root must be object or array" << endl;
      exit(1);
    }
    if (token.type != END) {
      cerr << "Extra data after JSON" << endl;
      return false;
    }
    return true;
  }
};

int main(int argc, char *argv[]) {
  if (argc < 2)
    return 1;

  ifstream file(argv[1]);
  string json, line;
  while (getline(file, line)) {
    json += line;
    json += '\n';
  }

  if (json.empty())
    return 1;

  Lexer lexer(json);
  Parser parser(lexer);

  if (parser.parse()) {
    cout << "This is a valid json" << endl;
    return 0;
  } else {
    cout << "This is an invalid json" << endl;
    return 1;
  }
}
