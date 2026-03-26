/*
 * compiler.c
 *
 *  Created on: 2025/01/10
 *      Author: Kimura
 */

#include "mpplc.h"

int token;
int indent_level = 1;
int while_flag = 0;
int string_length = 0;

int sub_procedure = 0;
int in_fpara = 0;
char procname[MAXSTRSIZE];
int type_num = 0;
int ttype = 0;
int ttype_1 = 0;
int ttype_2 = 0;
int ttype_1_1 = 0;
int ttype_1_2 = 0;
struct ID *p = NULL;
struct TYPE *tp = NULL;
struct TYPE *atp = NULL;
struct TYPE *fp = NULL;
struct TYPE *ftp = NULL;
struct TYPE *ctp = NULL;

int var_count = 1;
int var_count_tmp = 1;
int formal_flag = 0;
int plus_minus_flag = 0;
int tor_flag = 0;
int tand_flag = 0;
int sub_call = 0;
int re_call_flag = 0;

//week4
//char variable_name[MAXSTRSIZE];
char buf[MAXSTRSIZE];
int var_count_def = 1;
int relational_token = 0;
int writeln_token = 0;
int formal_gen_flag = 0;
int write_flag = 0;
int assignment_flag = 0;
int additive_token = 0;
int address_flag = 0;
int push_flag = 0;
int array_flag = 0;
int multiple_flag = 0;
int additive_flag = 0;
int relational_flag = 0;
int writeln_type = 0;
int integer_flag = 0;
int call_flag = 0;
int writeline_flag = 0;
int readline_flag = 0;
int indent_output_flag = 0;
int condition_flag = 0;
int not_flag = 0;
int array1_flag = 0;
int minus_flag = 0;
int expression_flag = 0;
int char_flag = 0;

void print_indent();
void print_blank();
int parse_error(char *mes);
int parse_block();
int parse_variable_declaration();
int parse_variable_names();
int parse_type();
int parse_array_type();
int parse_subprogram_declaration();
int parse_formal_parameters();
int parse_compound_statement();
int parse_statement();
int parse_condition_statement();
int parse_iteration_statement();
int parse_call_statement();
int parse_expressions();
int parse_assignment_statement();
int parse_variable();
int parse_expression();
int parse_simple_expression();
int parse_term();
int parse_factor();
int parse_input_statement();
int parse_output_statement();
int parse_output_format();

/* string of each token */
char *token_str[NUMOFTOKEN + 1] = {
  "",        "",        "program", "var",     "array",     "of",
  "begin",   "end",     "if",      "then",    "else",      "procedure",
  "return",  "call",    "while",   "do",      "not",       "or",
  "div",     "and",     "char",    "integer", "boolean",   "readln",
  "writeln", "true",    "false",   "",        "",          "+",
  "-",       "*",       "=",       "<>",      "<",         "<=",
  ">",       ">=",      "(",       ")",       "[",         "]",
  ":=",      ".",       ",",       ":",       ";",         "read",
  "write",   "break"};

void print_indent(){
	int i;
    for (i = 0; i < 4 * indent_level; i++) {
        printf(" ");
    }
}

void print_blank(){
	if(token != TSEMI && token != TDOT && token != TEND && token != TELSE){
		printf(" ");
	}
}

int parse_error(char *mes) {
	fprintf(stderr, "\nERROR: %s at line %d\n", mes, get_linenum());
  return ERROR;
}

int parse_program(){
	if(token != TPROGRAM){
		return(parse_error("Keyword 'program' is not found"));
	}
	//printf("%s", token_str[token]);
	token = scan();
	//print_blank();
	if(token != TNAME){
		return(parse_error("Program name is not found"));
	}
	//printf("%s", string_attr);
	gen_start(string_attr);
	token = scan();
	if(token != TSEMI){
		return(parse_error("Semicolon is not found"));
	}
	//printf("%s\n", token_str[token]);
	token = scan();
	if(token != TBEGIN){
		//print_indent();
	}
	if(parse_block() == ERROR){
		return(ERROR);
	}
	if(token != TDOT){
		return(parse_error("Period is not found at the end of program"));
	}
	//printf("%s", token_str[token]);
	token = scan();
	return(NORMAL);
}

int parse_block(){
	int label1;
	label1 = get_label_num();
	gen_label(label1);
	while(token == TVAR || token == TPROCEDURE){
		if(token == TVAR){
			if(parse_variable_declaration() == ERROR){
				return(ERROR);
			}
			if(token != TBEGIN){
				//print_indent();
			}
		}
		else if(token == TPROCEDURE){
			if(parse_subprogram_declaration() == ERROR){
				return(ERROR);
			}
			if(token != TBEGIN){
				//print_indent();
			}
		}
	}
	indent_level = 0;
	gen_label(label1);
	gen_code("LAD", "GR0,0");
	if(parse_compound_statement() == ERROR){
		return(ERROR);
	}
	gen_code("CALL", "FLUSH");
	gen_code_only("RET");
	return(NORMAL);
}

int parse_variable_declaration(){
	if(token != TVAR){
		return(parse_error("Keyword 'var' is not found"));
	}
	//printf("%s\n", token_str[token]);
	indent_level++;
	//print_indent();
	token = scan();
	if(parse_variable_names() == ERROR){
		return(ERROR);
	}
	if(token != TCOLON){
		return(parse_error("Colon is not found"));
	}
	//printf("%s", token_str[token]);
	token = scan();
	//print_blank();
	if(parse_type() == ERROR){
		return(ERROR);
	}
	gen_variable_name();
	if(token != TSEMI){
		return(parse_error("Semicolon is not found"));
	}
	//printf("%s\n", token_str[token]);
	token = scan();
	while(token == TNAME){
		//print_indent();
		if(parse_variable_names() == ERROR){
			return(ERROR);
		}
		if(token != TCOLON){
			return(parse_error("Colon is not found"));
		}
		//printf("%s", token_str[token]);
		token = scan();
		//print_blank();
		if(parse_type() == ERROR){
			return(ERROR);
		}
		gen_variable_name();
		if(token != TSEMI){
			return(parse_error("Semicolon is not found"));
		}
		//printf("%s\n", token_str[token]);
		token = scan();
	}
	indent_level--;
	return(NORMAL);
}

int parse_variable_names(){
	if(token != TNAME){
		return(parse_error("Name is not found"));
	}
	/*変数宣言（型以外)*/
	if((namelist_create(string_attr)) == ERROR){return(ERROR);}

	if(sub_procedure){
		local_deflinenum();
	}else{
		global_deflinenum();
	}

	//printf("%s", string_attr);
	//variable_nameが複数対応できるようにする
	//strcpy(variable_name, string_attr);

	token = scan();
	//print_blank();
	while(token == TCOMMA){
		var_count++;
		var_count_def++;
		//printf("%s", token_str[token]);
		token = scan();
		//print_blank();
		if(token != TNAME){
			return(parse_error("Name is not found"));
		}
		/*変数宣言（型以外)*/
		if((namelist_create(string_attr)) == ERROR){return(ERROR);}

		if(sub_procedure){
			local_deflinenum();
		}else{
			global_deflinenum();
		}

		//printf("%s", string_attr);
		token = scan();
		//print_blank();
	}
	return(NORMAL);
}

int parse_type(){
	switch(token){
	case TINTEGER:
	case TBOOLEAN:
	case TCHAR:
		if(token == TINTEGER){
			tp = type_create(TPINT);
			type_num = TPINT;
		}
		if(token == TBOOLEAN){
			tp = type_create(TPBOOL);
			type_num = TPBOOL;
		}
		if(token == TCHAR){
			tp = type_create(TPCHAR);
			type_num = TPCHAR;
		}
		//printf("%s", string_attr);
		token = scan();
		//print_blank();
		break;

	case TARRAY:
		tp = type_create(TPARRAY);
		type_num = TARRAY;
		if(parse_array_type() == ERROR){
			return ERROR;
		}
		break;

	default:
		return(parse_error("Type is not found"));
		break;
	}
	if(formal_flag){
		ftp = type_create(type_num);
		var_count_tmp = var_count;
		fp = globalidroot -> itp;
		while(var_count_tmp > 0){
			ftp = type_create(type_num);
			fp -> paratp = ftp;
			fp = fp -> paratp;
			var_count_tmp--;
		}
		var_count_tmp = 1;
		formal_flag = 0;
	}

	add_type(tp);
	var_count = 1;

	return(NORMAL);
}

int parse_array_type(){
	if(token != TARRAY){
		return(parse_error("Keyword 'array' is not found"));
	}
	//printf("%s", token_str[token]);
	token = scan();
	//print_blank();
	if(token != TLSQPAREN){
		return(parse_error("Left Square Paren is not found"));
	}
	//printf("%s", token_str[token]);
	token = scan();
	//print_blank();
	if(token != TNUMBER){
		return(parse_error("Unsigned number is not found"));
	}
	tp -> arraysize = num_attr;
	//printf("%d", num_attr);
	token = scan();
	//print_blank();
	if(token != TRSQPAREN){
		return(parse_error("Right Square PAREN is not found"));
	}
	//printf("%s", token_str[token]);
	token = scan();
	//print_blank();
	if(token != TOF){
		return(parse_error("Keyword 'of' is not found"));
	}
	//printf("%s", token_str[token]);
	token = scan();
	//print_blank();
	if(token != TINTEGER && token != TBOOLEAN && token != TCHAR){
		return(parse_error("Standard type is not found"));
	}
	if(token == TINTEGER){
		atp = type_create(TPARRAYINT);
	}
	if(token == TBOOLEAN){
		atp = type_create(TPARRAYBOOL);
	}
	if(token == TCHAR){
		atp = type_create(TPARRAYCHAR);
	}
	tp -> etp = atp;


	//printf("%s", token_str[token]);
	token = scan();

	return(NORMAL);
}

int parse_subprogram_declaration(){
	if(token != TPROCEDURE){
		return(parse_error("Keyword 'procedure' is not found"));
	}
	//printf("%s", token_str[token]);
	token = scan();
	//print_blank();
	if(token != TNAME){
		return(parse_error("Procedure name is not found"));
	}
	strcpy(procname, string_attr);

	/*変数宣言（型以外)*/
	if((namelist_create(string_attr)) == ERROR){return(ERROR);}

	global_deflinenum();

	tp = type_create(TPPROC);
	add_type(tp);

	sub_procedure = 1;
	//printf("%s", string_attr);
	token = scan();
	//print_blank();
	if(token == TLPAREN){
		formal_gen_flag = 1;
		if(parse_formal_parameters() == ERROR){
			return(ERROR);
		}
	}
	if(token != TSEMI){
		return(parse_error("Semicolon is not found"));
	}
	//printf("%s\n", token_str[token]);
	//print_indent();
	token = scan();
	if(token == TVAR){
		//print_indent();
		indent_level++;
		if(parse_variable_declaration() == ERROR){
			return(ERROR);
		}
		indent_level--;
		//print_indent();
	}
	gen_procedure_name(procname);
	if(formal_gen_flag){
		gen_code("POP", "GR2");
	}
	formal_argment_reference();
	if(formal_gen_flag){
		gen_code("PUSH", "0,GR2");
	}
	formal_gen_flag = 0;

	re_call_flag = 1;
	if(parse_compound_statement() == ERROR){
		return(ERROR);
	}
	re_call_flag = 0;
	if(token != TSEMI){
		return(parse_error("Semicolon is not found"));
	}
	sub_procedure = 0;

	//print_local_nametab();
	store_local_nametab();
	//printf("%s\n", token_str[token]);
	gen_code_only("RET");

	token = scan();

	return(NORMAL);
}

int parse_formal_parameters(){
	formal_flag = 1;
	//1: 仮引数
	in_fpara = 1;
	if(token != TLPAREN){
		return(parse_error("Left Paren is not found"));
	}
	//printf("%s", token_str[token]);
	token = scan();
	//print_blank();
	if(parse_variable_names() == ERROR){
		return(ERROR);
	}
	if(token != TCOLON){
		return(parse_error("Colon is not found"));
	}
	//printf("%s", token_str[token]);
	token = scan();
	//print_blank();
	if(parse_type() == ERROR){
		return(ERROR);
	}
	gen_variable_name();
	if(type_num != TPINT && type_num != TPBOOL && type_num != TPCHAR){
		return(parse_error("Non-standard type appears in the temporary argument section"));
	}

	while(token == TSEMI){
		//printf("%s\n", token_str[token]);
		//print_indent();
		token = scan();
		if(parse_variable_names() == ERROR){
			return(ERROR);
		}
		if(token != TCOLON){
			return(parse_error("Colon is not found"));
		}
		//printf("%s", token_str[token]);
		token = scan();
		//print_blank();
		if(parse_type() == ERROR){
			return(ERROR);
		}
		gen_variable_name();
		if(type_num != TPINT && type_num != TPBOOL && type_num != TPCHAR){
			return(parse_error("Non-standard type appears in the temporary argument section"));
		}
	}
	if(token != TRPAREN){
		return(parse_error("Right Paren is not found"));
	}
	//printf("%s", token_str[token]);
	token = scan();
	//print_blank();
	//0: 通常の変数
	in_fpara = 0;

	return(NORMAL);
}

int parse_compound_statement(){
	if(token != TBEGIN){
		return(parse_error("Keyword 'begin' is not found"));
	}
	//printf("%s", token_str[token]);
	token = scan();
	if(token != TEND){
		//printf("\n");
		indent_level++;
		//print_indent();
	}
	if(parse_statement() == ERROR){
		return(ERROR);
	}
	while(token == TSEMI){
		//printf("%s", token_str[token]);
		token = scan();
		if(token == TEND){
			break;
		}
		//printf("\n");
		//print_indent();
		if(parse_statement() == ERROR){
			return(ERROR);
		}
	}
	if(token != TEND){
		return(parse_error("Keyword 'end' is not found"));
	}
	//printf("\n");
	indent_level--;
	//print_indent();
	//printf("%s", token_str[token]);
	token = scan();

	return(NORMAL);
}

int parse_statement(){
	switch(token){
	case TNAME:
		if(parse_assignment_statement() == ERROR){
			return(ERROR);
		}
		break;

	case TIF:
		if(parse_condition_statement() == ERROR){
			return(ERROR);
		}
		break;

	case TWHILE:
		if(parse_iteration_statement() == ERROR){
			return(ERROR);
		}
		break;

	case TBREAK:
		if(while_flag == 0){
			return(parse_error("Break is error"));
		}
		//printf("%s", token_str[token]);
		token = scan();
		//print_blank();
		break;

	case TCALL:
		if(parse_call_statement() == ERROR){
			return(ERROR);
		}
		break;

	case TRETURN:
		//printf("%s", token_str[token]);
		token = scan();
		//print_blank();
		break;

	case TREAD:
	case TREADLN:
		if(parse_input_statement() == ERROR){
			return(ERROR);
		}
		break;

	case TWRITE:
	case TWRITELN:
		if(parse_output_statement() == ERROR){
			return(ERROR);
		}
		break;

	case TBEGIN:
		if(parse_compound_statement() == ERROR){
			return(ERROR);
		}
		break;

	default: // enpty_statement process
		break;
	}
	return(NORMAL);
}

int parse_condition_statement(){
	int label1, label2;
	if(token != TIF){
		return(parse_error("Keyword 'if' is not found"));
	}
	//printf("%s", token_str[token]);
	token = scan();
	//print_blank();
	condition_flag = 1;
	if(parse_expression() == ERROR){
		return(ERROR);
	}
	condition_flag = 0;
	if(ttype != TPBOOL){
		return(parse_error("The type of the branch expression is not of type boolean"));
	}
	if(token != TTHEN){
		return(parse_error("Keyword 'them' is not found"));
	}
	//printf("%s\n", token_str[token]);
	if(address_flag && !relational_flag && !additive_flag && !multiple_flag && !not_flag && !array1_flag){
		gen_code("LD", "GR1,0,GR1");
	}
	label1 = get_label_num();
	gen_code("CPA", "GR1,GR0");
	gen_code_label("JZE", label1);

	indent_level++;
	//print_indent();
	token = scan();
	if(parse_statement() == ERROR){
		return(ERROR);
	}
	indent_level--;
	if(token == TELSE){
		//printf("\n");
		//print_indent();
		//printf("%s\n", token_str[token]);
		label2 = get_label_num();
		gen_code_label("JUMP", label2);
		gen_label(label1);

		indent_level++;
		//print_indent();
		token = scan();
		if(parse_statement() == ERROR){
			return(ERROR);
		}
		gen_label(label2);
		indent_level--;
	}else{
		gen_label(label1);
	}
	return(NORMAL);
}

int parse_iteration_statement(){
	int label1, label2;
	if(token != TWHILE){
		return(parse_error("Keyword 'while' is not found"));
	}
	label1 = get_label_num();
	label2 = get_label_num();
	gen_label(label1);
	while_flag = 1;
	//printf("%s", token_str[token]);
	token = scan();
	//print_blank();
	if(parse_expression() == ERROR){
		return(ERROR);
	}
	if(address_flag && !relational_flag && !additive_flag && !multiple_flag && !not_flag && !array1_flag){
		gen_code("LD", "GR1,0,GR1");
	}

	gen_code("CPA", "GR1,GR0");
	gen_code_label("JZE", label2);

	if(ttype != TPBOOL){
		return(parse_error("The type of the branch expression is not of type boolean"));
	}
	if(token != TDO){
		return(parse_error("Keyword 'do' is not found"));
	}
	//printf("%s\n", token_str[token]);
	indent_level++;
	//print_indent();
	token = scan();
	if(parse_statement() == ERROR){
		return(ERROR);
	}
	gen_code_label("JUMP", label1);
	gen_label(label2);

	indent_level--;
	return(NORMAL);
}

int parse_call_statement(){
	char buf_call[MAXSTRSIZE];

	call_flag = 1;
	if(token != TCALL){
		return(parse_error("Keyword 'call' is not found"));
	}
	//printf("%s", token_str[token]);
	token = scan();
	snprintf(buf_call, sizeof(buf_call), "$%.1022s", string_attr);
	//print_blank();
	if(token != TNAME){
		return(parse_error("Keyword 'name' is not found"));
	}
	if(re_call_flag){
		if(!strcmp(procname, string_attr)){
			return(parse_error("Recursive calls are prohibited"));
		}
	}
	if(sub_procedure){
		sub_procedure = 0;
		sub_call = 1;
	}
	if((p = search_nametab(string_attr)) == NULL){
		return(error("Undefined procedure is used"));
	}
	if(sub_call){
		sub_procedure = 1;
	}
	if((add_refline(p)) == ERROR){
		return(ERROR);
	}
	//printf("%s", string_attr);
	token = scan();
	//print_blank();
	if(token == TLPAREN){
		//printf("%s", token_str[token]);
		token = scan();
		//print_blank();
		if(parse_expressions() == ERROR){
			return(ERROR);
		}
		if(token != TRPAREN){
			return(parse_error("Right Paren is not found"));
		}
		//printf("%s", token_str[token]);
		token = scan();
		//print_blank();
	}
	gen_code("CALL", buf_call);

	call_flag = 0;
	return(NORMAL);
}

int parse_expressions(){
	ctp = p -> itp -> paratp;
	if(parse_expression() == ERROR){
		return(ERROR);
	}
	if(push_flag || !call_flag){
		gen_code("PUSH", "0,GR1");
	}else{
		gen_code("LAD", "GR2,=0");
		gen_code("ST", "GR1,0,GR2");
		gen_code("PUSH", "0,GR2");
	}
	if(ttype != ctp -> ttype){
		return(parse_error("Expression and dummy argument types do not match"));
	}
	while(token == TCOMMA){
		ctp = ctp -> paratp;
		//printf("%s", token_str[token]);
		token = scan();
		//print_blank();
		if(parse_expression() == ERROR){
			return(ERROR);
		}
		if(ttype != ctp -> ttype){
			return(parse_error("Expression and dummy argument types do not match"));
		}
		if(push_flag || !call_flag){
			gen_code("PUSH", "0,GR1");
		}else{
			gen_code("LAD", "GR2,=0");
			gen_code("ST", "GR1,0,GR2");
			gen_code("PUSH", "0,GR2");
		}
	}
	return(NORMAL);
}

int parse_assignment_statement(){
	assignment_flag = 1;
	if(parse_variable() == ERROR){
		return(ERROR);
	}
	gen_code("PUSH", "0,GR1");
	if(token != TASSIGN){
		return(parse_error("Assign is not found"));
	}
	//printf("%s", token_str[token]);
	token = scan();
	//print_blank();
//	multiple_flag = 0;
//	additive_flag = 0;
//	relational_flag = 0;
	if(parse_expression() == ERROR){
		return(ERROR);
	}
	ttype_2 = ttype;
	if(ttype != ttype_2){
		return(parse_error("The left-hand side of the assignment statement and the type of the expression are different"));
	}
	if((multiple_flag == 0) && (additive_flag == 0) && (relational_flag == 0)){
		if(address_flag){
			gen_code("LD", "GR1,0,GR1");
		}
	}
	gen_code("POP", "GR2");
	gen_code("ST", "GR1,0,GR2");

	assignment_flag = 0;
	return(NORMAL);
}

int parse_variable(){
	int type;
	int ispara;
	int arraysize_tmp;
	int address_flag_tmp;
	char buf_temp[MAXSTRSIZE];
	char buf_arraysize[MAXSTRSIZE];

	if(token != TNAME){
		return(parse_error("Keyword 'name' is not found"));
	}
	/*変数の参照*/
	if((p = search_nametab(string_attr)) == NULL){
		if(sub_procedure){
			sub_procedure = 0;
			if((p = search_nametab(string_attr)) == NULL){
				return(error("Undefined variable is used"));
			}
			create_variable_shape(p -> name, buf_temp, &type);
			sub_procedure = 1;
		}else{
			return(error("Undefined variable is used"));
		}
	}else{
		create_variable_shape(p -> name, buf_temp, &type);
	}

	add_refline(p);

	ttype = p -> itp -> ttype;
	ispara = p -> ispara;

	//printf("%s", string_attr);
	token = scan();
	//print_blank();
	if(token == TLSQPAREN){
		arraysize_tmp = p -> itp -> arraysize;
		ttype_1_2 = p -> itp -> etp ->ttype;
		if(ttype != TPARRAY){
			return(parse_error("Variable name type is not array type"));
		}
		//printf("%s", token_str[token]);
		token = scan();
		//print_blank();
		if(parse_expression() == ERROR){
			return(ERROR);
		}
		if(ttype != TPINT){
			return(parse_error("Expression type is not integer type"));
		}
		if(token != TRSQPAREN){
			return(parse_error("Right Square Paren is not found"));
		}
		//printf("%s", token_str[token]);
		token = scan();
		//print_blank();
		switch(ttype_1_2){
		case TPARRAYINT:
			ttype = TPINT;
			break;

		case TPARRAYCHAR:
			ttype = TPCHAR;
			break;

		case TPARRAYBOOL:
			ttype = TPBOOL;
			break;
		}
		array1_flag = 1;
		array_flag = 1;
		address_flag_tmp = address_flag;
	}
	address_flag = 1;

	if(array_flag){
		if(address_flag_tmp){
			gen_code("LD", "GR1,0,GR1");
		}
		gen_code("CPA", "GR1,GR0");
		gen_code("JMI", "EROV");
		sprintf(buf_arraysize, "GR2,%d", arraysize_tmp - 1);
		gen_code("LAD", buf_arraysize);
		gen_code("CPA", "GR1,GR2");
		gen_code("JPL", "EROV");
		snprintf(buf, sizeof(buf), "GR1,%.1015s,GR1", buf_temp);
		if(condition_flag || (token == TPLUS) || (token == TNOTEQ) || write_flag){
			gen_code("LD", buf);
		}else{
			gen_code("LAD", buf);
		}
		array_flag = 0;
	}else{
		snprintf(buf, sizeof(buf), "GR1,%.1019s", buf_temp);
		if(ispara){
			gen_code("LD", buf);
		}else{
			gen_code("LAD", buf);
		}
	}

	return(NORMAL);
}

int parse_expression(){
	relational_flag = 0;
	additive_flag = 0;
	multiple_flag = 0;
	not_flag = 0;
	array1_flag = 0;
	expression_flag = 0;
	if(parse_simple_expression() == ERROR){
		return(ERROR);
	}

	ttype_1 = ttype;
	while(token == TEQUAL || token == TNOTEQ || token == TLE || token == TLEEQ || token == TGR || token == TGREQ){
		int label1, label2;
		relational_flag = 1;
		relational_token = token;
		//printf("%s", token_str[token]);
		if(address_flag && !additive_flag && !multiple_flag && !not_flag && !array1_flag){
			if(!expression_flag){
				gen_code("LD", "GR1,0,GR1");
			}else{
				expression_flag = 0;
			}
		}
		multiple_flag = 0;
		gen_code("PUSH", "0,GR1");

		token = scan();
		//print_blank();
		if(parse_simple_expression() == ERROR){
			return(ERROR);
		}
		if(address_flag){
			push_flag = 1;
		}else{
			push_flag = 0;
		}
		ttype_2 = ttype;
		if(ttype_1 != ttype_2){
			return(parse_error("Relational operators have different types of operators"));
		}
		ttype = TPBOOL;
		if(address_flag && !additive_flag && !multiple_flag){
			if(!expression_flag){
				gen_code("LD", "GR1,0,GR1");
			}else{
				expression_flag = 0;
			}
		}
		gen_code("POP", "GR2");
		gen_code("CPA", "GR2,GR1");
		label1 = get_label_num();
		label2 = get_label_num();
		switch(relational_token){
		case TEQUAL:
			gen_code_label("JZE", label1);
			break;
		case TLE:
			gen_code_label("JMI", label1);
			break;

		case TLEEQ:
			gen_code_label("JMI", label1);
			gen_code_label("JZE", label1);
			break;

		case TGR:
			gen_code_label("JPL", label1);
			break;

		case TGREQ:
			gen_code_label("JPL", label1);
			gen_code_label("JZE", label1);
			break;

		case TNOTEQ:
			gen_code_label("JPL", label1);
			gen_code_label("JMI", label1);
		}
		gen_code("LAD", "GR1,0");
		gen_code_label("JUMP", label2);
		gen_label(label1);
		gen_code("LAD", "GR1,1");
		gen_label(label2);
	}

	return(NORMAL);
}

int parse_simple_expression(){
	if(token == TPLUS || token == TMINUS){
		//printf("%s", token_str[token]);
		if(token == TMINUS){
			minus_flag = 1;
		}
		token = scan();
		//print_blank();
		plus_minus_flag = 1;
	}
	if(parse_term() == ERROR){
		return(ERROR);
	}
	if(plus_minus_flag == 1){
		if(ttype != TPINT){
			return(parse_error("It's not an integer"));
		}
		plus_minus_flag = 0;
	}
	if(minus_flag){
		gen_code("LD", "GR2,0,GR1");
		gen_code("PUSH", "0,GR2");
		gen_code("LAD", "GR2,-1");
		gen_code("POP", "GR3");
		gen_code("MULA", "GR2,GR3");
		gen_code("ST", "GR2,0,GR1");
		minus_flag = 0;
	}
	while(token == TPLUS || token == TMINUS || token == TOR){
		additive_flag = 1;
		additive_token = token;
		if(address_flag && !multiple_flag && !relational_flag && !not_flag && !array1_flag){
			push_flag = 1;
			if(!expression_flag){
				gen_code("LD", "GR1,0,GR1");
			}else{
				expression_flag = 0;
			}
		}else{
			push_flag = 0;
		}
		gen_code("PUSH", "0,GR1");

		ttype_1_1 = ttype;
		if(token == TOR){
			tor_flag = 1;
			if(ttype != TPBOOL){
				return(parse_error("It's not an boolean"));
			}
		}else{
			if(ttype != TPINT){
				return(parse_error("It's not an integer"));
			}
		}
		//printf("%s", token_str[token]);
		token = scan();
		//print_blank();
		if(parse_term() == ERROR){
			return(ERROR);
		}
		if(address_flag && !multiple_flag && !relational_flag){
			if(!expression_flag){
				gen_code("LD", "GR1,0,GR1");
			}else{
				expression_flag = 0;
			}
		}
		gen_code("POP", "GR2");
		if(additive_token == TPLUS){
			if(address_flag){
				push_flag = 1;
			}else{
				push_flag = 0;
			}
			gen_code("ADDA", "GR1,GR2");
			gen_code("JOV", "EOVF");
		}else if(additive_token == TMINUS){
			gen_code("SUBA", "GR2,GR1");
			gen_code("JOV", "EOVF");
			gen_code("LD", "GR1,GR2");
		}else if(additive_token == TOR){
			if(address_flag){
				push_flag = 1;
			}else{
				push_flag = 0;
			}
			gen_code("OR", "GR1,GR2");
		}

		ttype_2 = ttype;
		if(ttype_1_1 != ttype_2){
			if(tor_flag){
				tor_flag = 0;
				return(parse_error("It's not an boolean"));
			}else{
				return(parse_error("It's not an integer"));
			}
		}
	}
	return(NORMAL);
}

int parse_term(){
	int opr;
	if(parse_factor() == ERROR){
		return(ERROR);
	}
	if(address_flag){
		push_flag = 1;
	}else{
		push_flag = 0;
	}
//	if(write_flag == 0 && assignment_flag == 0){
//		gen_code("PUSH", "0,GR1");
//	}

	while(token == TSTAR || token == TDIV || token == TAND){
		if(address_flag && !additive_flag && !relational_flag && !multiple_flag && !not_flag && !array1_flag){
			if(!expression_flag){
				gen_code("LD", "GR1,0,GR1");
			}else{
				expression_flag = 0;
			}
		}
		multiple_flag = 1;
		//資料とは異なる位置
		gen_code("PUSH", "0,GR1");

		opr = token;
		if(token == TAND){
			tand_flag = 1;
			if(ttype != TPBOOL){
				return(parse_error("It's not an boolean"));
			}
		}else{
			if(ttype != TPINT){
				return(parse_error("It's not an integer"));
			}
		}
		//printf("%s", token_str[token]);
		token = scan();
		//print_blank();
		if(parse_factor() == ERROR){
			return(ERROR);
		}
		//強引
		multiple_flag = 1;
		if(address_flag && !additive_flag && !relational_flag){
			if(!expression_flag){
				gen_code("LD", "GR1,0,GR1");
			}else{
				expression_flag = 0;
			}
		}
		gen_code("POP", "GR2");

		if(tand_flag){
			tand_flag = 0;
			if(ttype != TPBOOL){
				return(parse_error("It's not an boolean"));
			}
			ttype = TPBOOL;
		}else{
			if(ttype != TPINT){
				return(parse_error("It's not an integer"));
			}
			ttype = TPINT;
		}
		if(opr == TSTAR){
			if(address_flag){
				push_flag = 1;
			}else{
				push_flag = 0;
			}
			gen_code("MULA", "GR1,GR2");
			gen_code("JOV", "EOVF");
		}else if(opr == TDIV){
			gen_code("DIVA", "GR2,GR1");
			gen_code("JOV", "EOVF");
			gen_code("LD", "GR1,GR2");
		}else if(opr == TAND){
			if(address_flag){
				push_flag = 1;
			}else{
				push_flag = 0;
			}
			gen_code("AND", "GR1,GR2");
		}
	}
	return(NORMAL);
}

int parse_factor(){
	int token_tmp;
	switch(token){
	//ttype = 0;
	case TNAME:
		if(parse_variable() == ERROR){
			return(ERROR);
		}
		break;

	case TNUMBER:
		address_flag = 0;
		sprintf(buf, "GR1,%d", num_attr);
		gen_code("LAD", buf);
		ttype = TPINT;
		if(multi_zero_flag > 0){
			while(multi_zero_flag > 0){
				//printf("0");
				multi_zero_flag--;
			}
		}else{
			//printf("%d", num_attr);
		}
		token = scan();
		//print_blank();
		break;
	case TFALSE:
	case TTRUE:
		address_flag = 0;
		ttype = TPBOOL;
		//printf("%s", token_str[token]);
		if(token == TFALSE){
			gen_code("LAD", "GR1,0");
		}
		else{
			gen_code("LAD", "GR1,1");
		}
		token = scan();
		//print_blank();
		break;
	case TSTRING:
		address_flag = 0;
		ttype = TPCHAR;
		//printf("%s", string_attr);
//		if(tinteger_flag){
//			assignment_integer_flag = 1;
//			if(!strcmp(string_attr, "' '")){
//				gen_code("LAD", "GR1,32");
//			}
//		}else if(!strcmp(string_attr, "' '")){
//			gen_code("LAD", "GR1,32");
//		}
		gen_code_int("LAD\tGR1,", string_attr[1]);
		token = scan();
		//print_blank();
		break;

	case TLPAREN:
		//printf("%s", token_str[token]);
		token = scan();
		//print_blank();
		if(parse_expression() == ERROR){
			return(ERROR);
		}
		expression_flag = 1;
		relational_flag = 0;
		additive_flag = 0;
		multiple_flag = 0;
		not_flag = 0;
		array1_flag = 0;
		if(token != TRPAREN){
			return(parse_error("Right Paren is not found"));
		}
		//printf("%s", token_str[token]);
		token = scan();
		//print_blank();
		break;

	case TNOT:
		not_flag = 1;
		//printf("%s", token_str[token]);
		token = scan();
		//print_blank();
		if(parse_factor() == ERROR){
			return(ERROR);
		}
		if(address_flag && !relational_flag && !additive_flag && !multiple_flag){
			gen_code("LD", "GR1,0,GR1");
		}
		int label1,label2;
		label1 = get_label_num();
		label2 = get_label_num();
		gen_code("CPA", "GR1,GR0");
		gen_code_label("JZE", label1);
		gen_code("LAD", "GR1,0");
		gen_code_label("JUMP", label2);
		gen_label(label1);
		gen_code("LAD", "GR1,1");
		gen_label(label2);

		if(ttype != TPBOOL){
			return(parse_error("Not a “boolean” type"));
		}
		ttype = TPBOOL;
		break;

	case TINTEGER:
	case TBOOLEAN:
	case TCHAR:
		if(token == TCHAR){
			char_flag = 1;
		}
		integer_flag = 1;
		token_tmp = token;
		if(token == TINTEGER){
			ttype = TPINT;
		}
		if(token == TBOOLEAN){
			ttype = TPBOOL;
		}
		if(token == TCHAR){
			ttype = TPCHAR;
		}
		writeln_type = ttype;
		//printf("%s", token_str[token]);
		token = scan();
		//print_blank();
		if(token != TLPAREN){
			return(parse_error("Left Paren is not found"));
		}
		//printf("%s", token_str[token]);
		token = scan();
		//print_blank();
		if(parse_expression() == ERROR){
			return(ERROR);
		}

		if(ttype != TPINT && ttype != TPBOOL && ttype != TPCHAR){
			return(parse_error("Not the standard type"));
		}
		if(token != TRPAREN){
			return(parse_error("Right Paren is not found"));
		}
		//printf("%s", token_str[token]);
		if(token_tmp == TBOOLEAN){
			int label1;
			label1 = get_label_num();
			if(address_flag && !additive_flag && !multiple_flag && !not_flag && !array1_flag){
				gen_code("LD", "GR1,0,GR1");
			}
			gen_code("CPA", "GR1,GR0");
			gen_code_label("JZE", label1);
			gen_code("LAD", "GR1,1");
			gen_label(label1);
		}else if(token_tmp == TCHAR){
			if(address_flag){
				gen_code("LD", "GR1,0,GR1");
			}
			gen_code("LAD", "GR2,#007F");
			gen_code("AND", "GR1,GR2");
		}
		token = scan();
		//print_blank();
		break;

	default:
		return(parse_error("Factor is not found"));
		break;
	}
	return(NORMAL);
}

int parse_input_statement(){
	if(token != TREAD && token != TREADLN){
		return(parse_error("Keyword 'read' or 'readln' is not found"));
	}
	if(token == TREADLN){
		readline_flag = 1;
	}
	//printf("%s", token_str[token]);
	token = scan();
	//print_blank();
	if(token == TLPAREN){
		//printf("%s", token_str[token]);
		token = scan();
		//gen_readln(string_attr);
		//print_blank();
		if(parse_variable() == ERROR){
			return(ERROR);
		}
		if(ttype != TPINT && ttype != TPCHAR){
			return(parse_error("Neither integer nor char type"));
		}
		while(token == TCOMMA){
			if(ttype == TPINT){
				gen_code("CALL", "READINT");
			}else if(ttype == TPCHAR){
				gen_code("CALL", "READCHAR");
			}
			//printf("%s", token_str[token]);
			token = scan();
			//print_blank();
			if(parse_variable() == ERROR){
				return(ERROR);
			}
			if(ttype != TPINT && ttype != TPCHAR){
				return(parse_error("Neither integer nor char type"));
			}
		}
		if(token != TRPAREN){
			return(parse_error("Right Paren is not found"));
		}
		//printf("%s", token_str[token]);
		token = scan();
		//print_blank();
	}
	if(ttype == TPINT){
		gen_code("CALL", "READINT");
	}else if(ttype == TPCHAR){
		gen_code("CALL", "READCHAR");
	}
	if(readline_flag){
		gen_code("CALL", "READLINE");
	}
	readline_flag = 0;
	return(NORMAL);
}

int parse_output_statement(){
	char buf_tmp[MAXSTRSIZE];
	write_flag = 1;
	if(token != TWRITE && token != TWRITELN){
		return(parse_error("Keyword 'write' or 'writeln' is not found"));
	}
	if(token == TWRITELN){
		writeline_flag = 1;
	}
	//printf("%s", token_str[token]);
	token = scan();
	//print_blank();
	if(token == TLPAREN){
		//printf("%s", token_str[token]);
		token = scan();
		//print_blank();
		if(parse_output_format() == ERROR){
			return(ERROR);
		}
		if(indent_output_flag){
			sprintf(buf_tmp, "GR2,%d", num_attr);
			indent_output_flag = 0;
		}else{
			sprintf(buf_tmp, "GR2,0");
		}
		if(writeln_token == TSTRING){
			gen_code("LAD", buf_tmp);
			gen_code("CALL", "WRITESTR");
		}else if(writeln_token == TPINT){
			if(address_flag && !multiple_flag && !additive_flag && !relational_flag && !not_flag && !array1_flag){
				gen_code("LD", "GR1,0,GR1");
			}
			gen_code("LAD", buf_tmp);
			gen_code("CALL", "WRITEINT");
			char_flag = 0;
		}else if(writeln_token == TPBOOL){
			gen_code("LAD", buf_tmp);
			gen_code("CALL", "WRITEBOOL");
		}else{
			if(address_flag && !multiple_flag && !additive_flag && !relational_flag && !not_flag && !array1_flag && !char_flag){
				gen_code("LD", "GR1,0,GR1");
			}
			gen_code("LAD", buf_tmp);
			gen_code("CALL", "WRITECHAR");
		}

		while(token == TCOMMA){
			//printf("%s", token_str[token]);
			token = scan();
			//print_blank();
			if(parse_output_format() == ERROR){
				return(ERROR);
			}
			if(indent_output_flag){
				sprintf(buf_tmp, "GR2,%d", num_attr);
				indent_output_flag = 0;
			}else{
				sprintf(buf_tmp, "GR2,0");
			}
			if(writeln_token == TSTRING){
				gen_code("LAD", buf_tmp);
				gen_code("CALL", "WRITESTR");
			}else if(writeln_token == TPINT){
				if(address_flag && !multiple_flag && !additive_flag && !relational_flag && !not_flag && !array1_flag){
					gen_code("LD", "GR1,0,GR1");
				}
				gen_code("LAD", buf_tmp);
				gen_code("CALL", "WRITEINT");
			}else if(writeln_token == TPBOOL){
				gen_code("LAD", buf_tmp);
				gen_code("CALL", "WRITEBOOL");
			}else{
				gen_code("LAD", buf_tmp);
				gen_code("CALL", "WRITECHAR");
			}
		}
		if(token != TRPAREN){
			return(parse_error("Right Paren is not found"));
		}
		//printf("%s", token_str[token]);
		token = scan();
		//print_blank();
	}
	if(writeline_flag){
		gen_code("CALL", "WRITELINE");
	}
	writeline_flag = 0;
	write_flag = 0;
	return(NORMAL);
}

int parse_output_format(){
	switch(token){
	case TSTRING:
		if(string_length != 1){
			char buffer[MAXSTRSIZE];
			writeln_token = TSTRING;
			//printf("%s", string_attr);
			//gen_writeln_string(string_attr);
			snprintf(buffer, sizeof(buffer), "GR1,=%.1018s", string_attr);
			gen_code("LAD", buffer);

			token = scan();
			//print_blank();
			break;
		}

	case TPLUS:
	case TMINUS:
	case TNAME:
	case TNUMBER:
	case TFALSE:
	case TTRUE:
	case TLPAREN:
	case TNOT:
	case TINTEGER:
	case TBOOLEAN:
	case TCHAR:
		if(parse_expression() == ERROR){
			return(ERROR);
		}
		if(ttype != TPINT && ttype != TPBOOL && ttype != TPCHAR){
			return(parse_error("Not the standard type"));
		}
		if(integer_flag){
			writeln_token = writeln_type;
			integer_flag = 0;
		}else{
			writeln_token = ttype;
		}

		if(token == TCOLON){
			indent_output_flag = 1;
			//printf("%s", token_str[token]);
			token = scan();
			//print_blank();
			if(token != TNUMBER){
				return(parse_error("Unsigned Integer is not found"));
			}
			//printf("%d", num_attr);
			token = scan();
			//print_blank();
		}
	}
	return(NORMAL);
}



