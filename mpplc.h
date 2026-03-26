/*
 * mpplc.h
 *
 *  Created on: 2025/01/10
 *      Author: Kimura
 */

#ifndef PP_H_
#define PP_H_

/* pp.h  */
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define MAXSTRSIZE 1024
#define MAXNUM 32768

/* Token */
#define	TNAME		1	/* Name : Alphabet { Alphabet | Digit } */
#define	TPROGRAM	2	/* program : Keyword */
#define	TVAR		3	/* var : Keyword */
#define	TARRAY		4	/* array : Keyword */
#define	TOF		5	/* of : Keyword */
#define	TBEGIN		6	/* begin : Keyword */
#define	TEND		7  	/* end : Keyword */
#define	TIF		8  	/* if : Keyword */
#define	TTHEN		9	/* then : Keyword */
#define	TELSE		10	/* else : Keyword */
#define	TPROCEDURE	11	/* procedure : Keyword */
#define	TRETURN		12	/* return : Keyword */
#define	TCALL		13	/* call : Keyword */
#define	TWHILE		14	/* while : Keyword */
#define	TDO		15 	/* do : Keyword */
#define	TNOT		16	/* not : Keyword */
#define	TOR		17	/* or : Keyword */
#define	TDIV		18 	/* div : Keyword */
#define	TAND		19 	/* and : Keyword */
#define	TCHAR		20	/* char : Keyword */
#define	TINTEGER	21	/* integer : Keyword */
#define	TBOOLEAN	22 	/* boolean : Keyword */
#define	TREADLN		23	/* readln : Keyword */
#define	TWRITELN	24	/* writeln : Keyword */
#define	TTRUE		25	/* true : Keyword */
#define	TFALSE		26	/* false : Keyword */
#define	TNUMBER		27	/* unsigned integer */
#define	TSTRING		28	/* String */
#define	TPLUS		29	/* + : symbol */
#define	TMINUS		30 	/* - : symbol */
#define	TSTAR		31 	/* * : symbol */
#define	TEQUAL		32 	/* = : symbol */
#define	TNOTEQ		33 	/* <> : symbol */
#define	TLE		34 	/* < : symbol */
#define	TLEEQ		35 	/* <= : symbol */
#define	TGR		36	/* > : symbol */
#define	TGREQ		37	/* >= : symbol */
#define	TLPAREN		38 	/* ( : symbol */
#define	TRPAREN		39 	/* ) : symbol */
#define	TLSQPAREN	40	/* [ : symbol */
#define	TRSQPAREN	41 	/* ] : symbol */
#define	TASSIGN		42	/* := : symbol */
#define	TDOT		43 	/* . : symbol */
#define	TCOMMA		44	/* , : symbol */
#define	TCOLON		45	/* : : symbol */
#define	TSEMI		46	/* ; : symbol */
#define	TREAD		47	/* read : Keyword */
#define	TWRITE		48	/* write : Keyword */
#define	TBREAK		49	/* break : Keyword */

#define NUMOFTOKEN	49

#define KEYWORDSIZE	28

#define S_ERROR  -1

#define NORMAL 0
#define ERROR 1

#define TPINT   2
#define TPCHAR  3
#define TPBOOL  4
#define TPARRAY 5
#define TPPROC  6

#define TPARRAYINT  7
#define TPARRAYCHAR 8
#define TPARRAYBOOL 9

extern struct KEY {
	char * keyword;
	int keytoken;
} key[KEYWORDSIZE];

struct TYPE {
	int ttype;
	/* TPINT TPCHAR TPBOOL TPARRAYINT TPARRAYCHAR TPARRAYBOOL
 TPPROC */
	int arraysize; /* 配列型の場合の配列サイズ */
	struct TYPE *etp; /* 配列型の場合の要素の型 */
	struct TYPE *paratp; /* 手続き型の場合の，仮引数の型リスト */
};

struct LINE {
	int reflinenum;
	struct LINE *nextlinep;
};

struct ID {
	char *name;
	char *procname;
	/* 手続き宣言内で定義されている時の手続き名．それ以外はNULL
	 */
	struct TYPE *itp; /* 型 */
	int ispara;
	/* 1:仮引数, 0:通常の変数 */
	int deflinenum;
	/* 定義行 */
	struct LINE *irefp; /* 参照行のリスト */
	struct ID *nextp;
} ;

extern struct ID *globalidroot;
extern struct ID *localidroot;

extern int error(char *mes);

extern int init_scan(char *filename);
extern int scan(void);
extern int get_linenum(void);
extern void end_scan(void);

extern int parse_program();

extern void init_nametab();
extern struct ID *search_nametab(char *np);
extern int namelist_create(char *np);
extern void global_deflinenum();
extern void local_deflinenum();
extern int add_refline(struct ID *p);
extern struct TYPE *type_create(int tn);
extern void add_type(struct TYPE *tp);
extern void release_nametab();
extern void store_local_nametab();
extern void print_nametab();
extern void root_sorted();

//4-week
int get_label_num(void);
void gen_label(int labelnum);
void gen_code(char*opc,char *opr);
void gen_code_only(char *opc);
void gen_code_label(char*opc, int label);
void gen_code_int(char *opc, char opr);
int create_output_file(char *filename_input);
void close_output_file();
void gen_start(char *program_name);
void gen_procedure_name(char *procedure_name);
void gen_variable_name();
void formal_argment_reference();
//void gen_writeln_string(char *string);
void create_variable_shape(char *variable_name, char *buffer, int *type);
//void gen_readln(char *variable_name);
void outlib(void);
void remove_single_quotes(char *string_attr);

extern int num_attr;
extern char string_attr[MAXSTRSIZE];
extern int linenum;
extern int token;
extern int string_length;
extern int multi_zero_flag;

extern int sub_procedure;
extern int in_fpara;
extern char procname[MAXSTRSIZE];
extern int var_count;

//week4
extern int var_count_def;


#endif /* PP_H_ */

