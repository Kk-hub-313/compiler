/*
 * scan.c
 *
 *  Created on: 2025/01/10
 *      Author: Kimura
 */

#include "mpplc.h"

//file pointer
FILE *file;

//pre character buffer
int cbuf;

char string_attr[MAXSTRSIZE]; // String buffer definition
int num_attr;                 // Numeric Attribute Definitions
int linenum;
int multi_zero_flag;

int is_keyword(char *str) {
	int i;
	for (i = 0; i < KEYWORDSIZE; i++) {
		if (strcmp(str, key[i].keyword) == 0) {
			return key[i].keytoken;  // If a keyword is found, return its token code
		}
	}
	return TNAME;  // If it is not a keyword, return the TNAME token code
}

int init_scan(char *filename){

	file = fopen(filename, "r");
	if(file == NULL){
		// If failed, returns negative value
		return -1;
	}

	// Initialize line number
	linenum = 1;

	// Read data from file (1 character)
	if((cbuf = fgetc(file)) != EOF){
		return 1;
	}else{
		return -1;	// If the file is empty
	}
}

int scan(){
	if (cbuf == EOF) {
		return S_ERROR;
	}
	switch(cbuf){
	case ' ': // blank space
	case '\t': // tab
		// Skip over blanks and tabs
		cbuf = fgetc(file);
		return scan();

	case 'a': case 'b': case 'c': case 'd': case 'e': case 'f': case 'g':
	case 'h': case 'i': case 'j': case 'k': case 'l': case 'm': case 'n':
	case 'o': case 'p': case 'q': case 'r': case 's': case 't': case 'u':
	case 'v': case 'w': case 'x': case 'y': case 'z':
	case 'A': case 'B': case 'C': case 'D': case 'E': case 'F': case 'G':
	case 'H': case 'I': case 'J': case 'K': case 'L': case 'M': case 'N':
	case 'O': case 'P': case 'Q': case 'R': case 'S': case 'T': case 'U':
	case 'V': case 'W': case 'X': case 'Y': case 'Z':{
		int i = 0;
		do{
			if(i >= MAXSTRSIZE){
				error("Character string is too long");
				return S_ERROR;
			}
			string_attr[i++] = cbuf;
			cbuf = fgetc(file);
		}while((cbuf >= 'a' && cbuf <= 'z') || (cbuf >= 'A' && cbuf <= 'Z') || (cbuf >= '0' && cbuf <= '9'));
		string_attr[i] = '\0'; // Add end of string

		// Determine if the keyword
		return is_keyword(string_attr);
	}

	// When the number
	case '0': case '1': case '2': case '3': case '4': case '5':
	case '6': case '7': case '8': case '9':
		multi_zero_flag = 0;
		num_attr = 0;
		do{
			num_attr = num_attr * 10 + (cbuf - '0');
			if(num_attr == 0){
				multi_zero_flag++;
			}
			if(num_attr > MAXNUM){
				error("numbers are too large");
				return S_ERROR;
			}
			cbuf = fgetc(file);
		}while(cbuf >= '0' && cbuf <= '9');
		return TNUMBER;

		// annotation time
	case '{':
		do{
			if(cbuf == EOF){
				return S_ERROR;
			}
			cbuf = fgetc(file);
		}while(cbuf != '}');
		cbuf = fgetc(file);
		return scan();
	case '/':
		cbuf = fgetc(file);
		if(cbuf != '*'){
			error("Unregistered string");
			return S_ERROR;
		}
		do{
			if(cbuf == EOF){
				return S_ERROR;
			}
			cbuf = fgetc(file);

			// Processing when '*' appears
			if(cbuf == '*'){
				cbuf = fgetc(file);
				if(cbuf == '/'){
					// End of annotation when '/' comes
					cbuf = fgetc(file);
					return scan();
				}
			}
		}while(cbuf != EOF);
		return S_ERROR;

		// newline case
	case '\r':
		linenum++;
		cbuf = fgetc(file);
		if(cbuf == '\n'){
			cbuf = fgetc(file);
		}
		return scan();
	case '\n':
		linenum++;
		cbuf = fgetc(file);
		if(cbuf == '\r'){
			cbuf = fgetc(file);
		}
		return scan();

		// string case
	case '\'':{
		int i = 0;
		string_attr[i++] = cbuf;
		string_length = 0;
		cbuf = fgetc(file);  // Read the next character
		while (1) {
			if (cbuf == EOF) {
				error("Unterminated string");
				return S_ERROR;
			}
			if(i >= MAXSTRSIZE){
				error("String is too long");
				return S_ERROR;
			}
			// Consecutive single quotes are treated as escaped single quotes
			if (cbuf == '\'') {
				string_attr[i++] = cbuf;
				cbuf = fgetc(file);  // Read the next character
				if (cbuf == '\'') {
					// Handled as escaped single quotes
					// Add single quotes to string buffer
					string_attr[i++] = '\'';
				} else {
					// End of string
					break;
				}
			} else {
				// Process normal characters
				string_attr[i++] = cbuf;
			}
			cbuf = fgetc(file);
			string_length++;
		}
		string_attr[i] = '\0'; // Add a terminating character
		return TSTRING; // Return as string token
		// Processing symbols
	}
	case '+':
		cbuf = fgetc(file);
		return TPLUS;
	case '-':
		cbuf = fgetc(file);
		return TMINUS;
	case '*':
		cbuf = fgetc(file);
		return TSTAR;
	case '=':
		cbuf = fgetc(file);
		return TEQUAL;
	case '<':
		cbuf = fgetc(file);
		if(cbuf == '>'){
			cbuf = fgetc(file);
			return TNOTEQ;
		}else if(cbuf == '='){
			cbuf = fgetc(file);
			return TLEEQ;
		}else{
			return TLE;
		}
	case '>':
		cbuf = fgetc(file);
		if(cbuf == '='){
			cbuf = fgetc(file);
			return TGREQ;
		}else{
			return TGR;
		}
	case '(':
		cbuf = fgetc(file);
		return TLPAREN;
	case ')':
		cbuf = fgetc(file);
		return TRPAREN;
	case '[':
		cbuf = fgetc(file);
		return TLSQPAREN;
	case ']':
		cbuf = fgetc(file);
		return TRSQPAREN;
	case ':':
		cbuf = fgetc(file);
		if(cbuf == '='){
			cbuf = fgetc(file);
			return TASSIGN;
		}else{
			return TCOLON;
		}
	case '.':
		cbuf = fgetc(file);
		return TDOT;
	case ',':
		cbuf = fgetc(file);
		return TCOMMA;
	case ';':
		cbuf = fgetc(file);
		return TSEMI;
	}
	error("undefined word");
	return S_ERROR;
}

int get_linenum(){
	return linenum;
}

void end_scan(){
	fclose(file);
}

