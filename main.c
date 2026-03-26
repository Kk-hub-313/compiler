/*
 * main.c
 *
 *  Created on: 2025/01/10
 *      Author: Kimura
 */

#include "mpplc.h"

/* keyword list */
struct KEY key[KEYWORDSIZE] = {
  {"and", TAND},         {"array", TARRAY},     {"begin", TBEGIN},
  {"boolean", TBOOLEAN}, {"break", TBREAK},     {"call", TCALL},
  {"char", TCHAR},       {"div", TDIV},         {"do", TDO},
  {"else", TELSE},       {"end", TEND},         {"false", TFALSE},
  {"if", TIF},           {"integer", TINTEGER}, {"not", TNOT},
  {"of", TOF},           {"or", TOR},           {"procedure", TPROCEDURE},
  {"program", TPROGRAM}, {"read", TREAD},       {"readln", TREADLN},
  {"return", TRETURN},   {"then", TTHEN},       {"true", TTRUE},
  {"var", TVAR},         {"while", TWHILE},     {"write", TWRITE},
  {"writeln", TWRITELN}};

/* Token counter */
int numtoken[NUMOFTOKEN + 1];

/* string of each token */
char *tokenstr[NUMOFTOKEN + 1] = {
  "",        "NAME",    "program", "var",     "array",     "of",
  "begin",   "end",     "if",      "then",    "else",      "procedure",
  "return",  "call",    "while",   "do",      "not",       "or",
  "div",     "and",     "char",    "integer", "boolean",   "readln",
  "writeln", "true",    "false",   "NUMBER",  "STRING",    "+",
  "-",       "*",       "=",       "<>",      "<",         "<=",
  ">",       ">=",      "(",       ")",       "[",         "]",
  ":=",      ".",       ",",       ":",       ";",         "read",
  "write",   "break"};

int main(int nc, char *np[]) {
	char *filename = np[1];

  if (nc < 2) {
    error("File name is not given.");
    return 0;
  }
  if (init_scan(np[1]) < 0) {
    error("Cannot open input file.");
	  end_scan();
    return 0;
  }

  token = scan();

  init_nametab();

  //printf("%-20s|%-30s|%-10s|%-10s\n", "Name", "Type", "Define.", "References");

  if (create_output_file(filename) != 0) {
      fprintf(stderr, "Error: Unable to proceed without output file\n");
      return EXIT_FAILURE;
  }

  parse_program();

  end_scan();

  //root_sorted();

  //print_nametab();

  release_nametab();

  outlib();

  close_output_file();

  return 0;
}

int error(char *mes) {
	fprintf(stderr, "\nERROR: %s at line %d\n", mes, get_linenum());
  return S_ERROR;
}


