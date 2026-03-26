/*
 * name-list.c
 *
 *  Created on: 2025/01/10
 *      Author: Kimura
 */

#include "mpplc.h"

struct ID *globalidroot = NULL;
struct ID *localidroot = NULL;
struct ID *localidroot_store = NULL;
struct ID *globalidroot_sorted = NULL;
struct ID *localidroot_sorted = NULL;
struct ID *sorted_root = NULL;

void init_nametab() {
	globalidroot = NULL;
	localidroot = NULL;
	localidroot_store = NULL;
	globalidroot_sorted = NULL;
	localidroot_sorted = NULL;
	sorted_root = NULL;
}

struct ID *search_nametab(char *np) { /* search the name pointed by np */
  struct ID *p;

  if (sub_procedure == 0){
	  for (p = globalidroot; p != NULL; p = p->nextp) {
		  if (!strcmp(np, p->name))
			  return (p);
	  }
  }
  if (sub_procedure == 1) {
	  for (p = localidroot; p != NULL; p = p->nextp) {
		  if (!strcmp(np, p->name) && !strcmp(p->procname, procname)){
			  return (p);
		  }
	  }
  }
  return (NULL);
}

int namelist_create(char *np) {
	struct ID *p;
	char *cp, *pn;

	if ((p = search_nametab(np)) != NULL){
		printf("%s is already defined", np);
		return(ERROR);
	}
	else {
		if ((p = (struct ID *)malloc(sizeof(struct ID))) == NULL) {
			error("Cannot malloc for p in namelist_create");
			return(ERROR);
		}
		if ((cp = (char *)malloc(strlen(np) + 1)) == NULL) {
			error("Cannot malloc for cp in namelist_create");
			return(ERROR);
		}
		if ((pn = (char *)malloc(strlen(np) + 1)) == NULL) {
			error("Cannot malloc for pn in namelist_create");
			return(ERROR);
		}
		strcpy(cp, np);
		strcpy(pn, procname);
		if (sub_procedure == 0) {
			p -> name = cp;
			p -> procname = NULL;
			p -> itp = NULL;
			p -> ispara = 0;
			p -> irefp = NULL;
			p -> nextp = globalidroot;
			globalidroot = p;
		}else if (sub_procedure == 1) {
			p -> name = cp;
			p -> procname = pn;
			p -> itp = NULL;
			p -> ispara = in_fpara;
			p -> irefp = NULL;
			p -> nextp = localidroot;
			localidroot = p;
		}
	}
	return(NORMAL);
}

void global_deflinenum(){
	globalidroot -> deflinenum = get_linenum();
}

void local_deflinenum(){
	localidroot -> deflinenum = get_linenum();
}

int add_refline(struct ID *p){
	struct LINE *p1 = NULL;
	struct LINE *p2 = NULL;

	if ((p1 = (struct LINE *)malloc(sizeof(struct LINE))) == NULL) {
		error("Cannot malloc for p1 in add_refline");
		return(ERROR);
	}

	p1 -> reflinenum = get_linenum();

	if(p -> irefp == NULL){
		p -> irefp = p1;
	}else{
		for(p2 = p -> irefp; p2 -> nextlinep != NULL; p2 = p2 -> nextlinep){};
		p2 -> nextlinep = p1;
	}
	return(NORMAL);
}

struct TYPE *type_create(int tn){
	struct TYPE *p;

	if ((p = (struct TYPE *)malloc(sizeof(struct TYPE))) == NULL) {
		error("Cannot malloc for p in type_create");
		return p;
	}

	p -> ttype = tn;
	p -> arraysize = 0;
	p -> etp = NULL;
	p -> paratp = NULL;

	return p;
}

void add_type(struct TYPE *tp){
	struct ID *p;

	if(sub_procedure == 0){
		p = globalidroot;
	}else{
		p = localidroot;
	}

	while(var_count > 0){
		p -> itp = tp;
		p = p -> nextp;
		var_count--;
	}
	var_count = 1;
}

void release_nametab() { /* Release tha data structure */
	struct ID *p, *q = NULL;

	for (p = globalidroot; p != NULL; p = q) {
		free(p->name);
		q = p->nextp;
		free(p);
	}

	for (p = localidroot; p != NULL; p = q) {
		free(p->name);
		q = p->nextp;
		free(p);
	}

	init_nametab();
}


void store_local_nametab() {
	if (localidroot_store == NULL) {
	    // 初回の呼び出し
	    localidroot_store = localidroot;
	} else {
	    // 末尾を探索して追加
	    struct ID *temp = localidroot_store;
	    while (temp->nextp != NULL) {
	        temp = temp->nextp;
	    }
	    temp->nextp = localidroot;
	}
	localidroot = NULL;

}

// 型名を文字列として返す関数
static char* type_name(struct TYPE *p) {
    static char buffer[MAXSTRSIZE]; // 結果を格納するバッファ
    memset(buffer, 0, MAXSTRSIZE);  // バッファを初期化

    if (p == NULL) {
        snprintf(buffer, MAXSTRSIZE, "unknown");
        return buffer;
    }

    switch (p->ttype) {
        case TPINT:
            snprintf(buffer, MAXSTRSIZE, "integer");
            break;
        case TPCHAR:
            snprintf(buffer, MAXSTRSIZE, "char");
            break;
        case TPBOOL:
            snprintf(buffer, MAXSTRSIZE, "boolean");
            break;
        case TPARRAYINT:
            snprintf(buffer, MAXSTRSIZE, "integer");
            break;
        case TPARRAYCHAR:
            snprintf(buffer, MAXSTRSIZE, "char");
            break;
        case TPARRAYBOOL:
            snprintf(buffer, MAXSTRSIZE, "boolean");
            break;
        case TPARRAY: {
            char element_type[MAXSTRSIZE];
            snprintf(element_type, MAXSTRSIZE, "%s", type_name(p->etp)); // 要素型を再帰取得
            if (snprintf(buffer, MAXSTRSIZE, "array[%d] of %s", p->arraysize, element_type) >= MAXSTRSIZE) {
                fprintf(stderr, "Warning: Output truncated.\n");
            }

            break;
        }
        case TPPROC: {
            char param_type[MAXSTRSIZE] = "";
            struct TYPE *tp = p->paratp;

            if (tp != NULL) { // パラメータが存在する場合
                snprintf(param_type, MAXSTRSIZE, "%s", type_name(tp));
                for (tp = tp->paratp; tp != NULL; tp = tp->paratp) {
                    strncat(param_type, ", ", MAXSTRSIZE - strlen(param_type) - 1);
                    strncat(param_type, type_name(tp), MAXSTRSIZE - strlen(param_type) - 1);
                }
                if (snprintf(buffer, MAXSTRSIZE, "procedure(%s)", param_type) >= MAXSTRSIZE) {
                    fprintf(stderr, "Warning: Output truncated.\n");
                }
            } else { // パラメータが存在しない場合
                snprintf(buffer, MAXSTRSIZE, "procedure");
            }
            break;
        }

        default:
            snprintf(buffer, MAXSTRSIZE, "unknown");
    }
    return buffer;
}

struct ID *sort_list(struct ID *head) {
    if (head == NULL || head->nextp == NULL) {
        return head; // 空リストか要素が1つだけのリストはそのまま返す
    }

    struct ID *sorted = NULL;

    //元のリストを1つずつ取り出して新しいリストに挿入
    while (head != NULL) {
        struct ID *current = head;
        head = head->nextp;

        if (sorted == NULL || strcmp(current->name, sorted->name) <= 0) {
            //先頭に挿入
            current->nextp = sorted;
            sorted = current;
        } else {
            //適切な位置に挿入
            struct ID *temp = sorted;
            while (temp->nextp != NULL && strcmp(temp->nextp->name, current->name) < 0) {
                temp = temp->nextp;
            }
            current->nextp = temp->nextp;
            temp->nextp = current;
        }
    }

    return sorted;
}

void print_nametab() {
    struct ID *p;
    struct LINE *lp;
    char name[MAXSTRSIZE] = "";

    for (p = sorted_root; p != NULL; p = p->nextp) {
        if (p->procname == NULL) {
            printf("%-20s|", p->name);
            char *typename_str = type_name(p->itp); // 型名を取得
            printf("%-30s", typename_str); // 型名を幅30で揃える
            printf("|%-10d", p->deflinenum);
            if (p->irefp == NULL) {
                printf("|");  // referencesがNULLの場合、|のみ表示
            } else {
                printf("|%d", p->irefp->reflinenum);
                for (lp = p->irefp->nextlinep; lp != NULL; lp = lp->nextlinep) {
                    printf(", %d", lp->reflinenum);
                }
            }
            printf("\n");
        } else {
            snprintf(name, MAXSTRSIZE, "%s:%s", p->name, p->procname);
            printf("%-20s|", name);
            char *typename_str = type_name(p->itp); // 型名を取得
            printf("%-30s", typename_str); // 型名を幅30で揃える
            printf("|%-10d", p->deflinenum);
            if (p->irefp == NULL) {
                printf("|");  // referencesがNULLの場合、|のみ表示
            } else {
                printf("|%d", p->irefp->reflinenum);
                for (lp = p->irefp->nextlinep; lp != NULL; lp = lp->nextlinep) {
                    printf(", %d", lp->reflinenum);
                }
            }
            printf("\n");
        }
    }
}

//リストを統合して名前順にソートする関数
struct ID *merge_and_sort(struct ID *list1, struct ID *list2) {
    struct ID *merged = NULL, *tail = NULL;

    //マージしながら名前順にソート
    while (list1 != NULL || list2 != NULL) {
        struct ID *min_node = NULL;

        if (list1 == NULL) {
            min_node = list2;
            list2 = list2->nextp;
        } else if (list2 == NULL) {
            min_node = list1;
            list1 = list1->nextp;
        } else if (strcmp(list1->name, list2->name) <= 0) {
            min_node = list1;
            list1 = list1->nextp;
        } else {
            min_node = list2;
            list2 = list2->nextp;
        }

        //マージされたリストにノードを追加
        if (merged == NULL) {
            merged = min_node;
            tail = merged;
        } else {
            tail->nextp = min_node;
            tail = min_node;
        }
    }

    return merged;
}

void root_sorted() {
	globalidroot_sorted = sort_list(globalidroot);
	localidroot_sorted = sort_list(localidroot_store);

	sorted_root = merge_and_sort(globalidroot_sorted, localidroot_sorted);
}

