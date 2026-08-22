#include <cstdio>
#include <cstdlib>
#include <string>

// The lexer returns one of these for known "special" things.
// Any unrecognized single character is returned as its own ASCII value
// (e.g. '+' just comes back as the int 43), so we start our named
// tokens at negative numbers to avoid clashing with real characters.
enum Token {
  tok_eof = -1,

  // commands
  tok_def = -2,
  tok_extern = -3,

  // primary
  tok_identifier = -4,
  tok_number = -5,
};

static std::string IdentifierStr; // filled in if the token is tok_identifier
static double NumVal;             // filled in if the token is tok_number

// gettok - reads characters from stdin and returns the next token.
static int gettok() {
  static int LastChar = ' ';

  // skip any whitespace
  while (isspace(LastChar))
    LastChar = getchar();

  // identifier: [a-zA-Z][a-zA-Z0-9]*
  if (isalpha(LastChar)) {
    IdentifierStr = LastChar;
    while (isalnum((LastChar = getchar())))
      IdentifierStr += LastChar;

    if (IdentifierStr == "def")
      return tok_def;
    if (IdentifierStr == "extern")
      return tok_extern;
    return tok_identifier;
  }

  // number: [0-9.]+  (not bulletproof - e.g. "1.2.3" would "work", but fine for now)
  if (isdigit(LastChar) || LastChar == '.') {
    std::string NumStr;
    do {
      NumStr += LastChar;
      LastChar = getchar();
    } while (isdigit(LastChar) || LastChar == '.');

    NumVal = strtod(NumStr.c_str(), nullptr);
    return tok_number;
  }

  // comment until end of line
  if (LastChar == '#') {
    do
      LastChar = getchar();
    while (LastChar != EOF && LastChar != '\n' && LastChar != '\r');

    if (LastChar != EOF)
      return gettok();
  }

  // check for end of file - don't eat the EOF
  if (LastChar == EOF)
    return tok_eof;

  // otherwise, just return the character as its ASCII value
  int ThisChar = LastChar;
  LastChar = getchar();
  return ThisChar;
}

int main() {
  while (true) {
    int tok = gettok();
    switch (tok) {
    case tok_eof:
      printf("EOF\n");
      return 0;
    case tok_def:
      printf("tok_def\n");
      break;
    case tok_extern:
      printf("tok_extern\n");
      break;
    case tok_identifier:
      printf("tok_identifier: %s\n", IdentifierStr.c_str());
      break;
    case tok_number:
      printf("tok_number: %f\n", NumVal);
      break;
    default:
      printf("char: %c\n", tok);
      break;
    }
  }
}