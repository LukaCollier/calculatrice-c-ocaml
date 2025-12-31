#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>

typedef struct Pile_c { // l'utilisation de typedef ne fonctionnant pas depuis mon ordinateur,je me suis aidé de la doc de c pour cette definition de type
    char *data;
    int max;
    int len;
} pile;

//typedef struct Pile_c pile; 
pile *create(int max) { // fonction créant une pile
    pile *p = malloc(sizeof(pile));
    p->max = max;
    p->len = 0;
    p->data = malloc(max * sizeof(char));
    return p;
}

bool est_vide(pile *p) { //verifie si la pile est vide ou non
    return p->len == 0;
}

void empiler(char c, pile *p) { // empile un element dans une pile 
    if (p->len == p->max) {
        return;
    } else {
        p->data[p->len] = c;
        p->len = p->len + 1;
    }
}

char top(pile *p) { // fonction permettant d'afficher l'element qui peut être dépiler
    if (!est_vide(p)) {
        return p->data[p->len - 1];
    }
    return '\0';
}

void depiler(pile *p) { //depile une pile
    if (!est_vide(p)) {
        p->len = p->len - 1;
    }
}

void freep(pile *p) { 
    if (p == NULL) {
        return;
    }
    if (p->data == NULL) {
        return;
    }
    free(p->data);
    free(p);
}

int lenp(pile *p) { //longeur d'une pile
    return p->len;
}

bool est_chiffre(char c) {
    return (c >= '0' && c <= '9');
}

bool est_operateur(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/' || c=='^' );
}

int priorite(char c) { //fonction donnant des priorité aux opérateurs
    if (c == '+' || c == '-') {
        return 1;
    } else if (c == '*' || c == '/') {
        return 2;
    }
    else if (c=='^'){
      return 3;
    }
    return 0;
}

bool mio(char c1, char c2) { //most_important_operator permet de comparer deux opérateur
    int pc1 = priorite(c1);
    int pc2 = priorite(c2);
    return pc1 <= pc2;
}

void itp(char *expr, int len) { // fonction permettant de transformer une notion infixe en postfixe
  pile *p = create(len);
  int i=0;
  char c;
  bool op_flag=true; //variable permettant l'utilisation de nombre négatif
  while (expr[i] != '\0') { // pour tout k<i les expr[k] est traité
    c = expr[i];
    if (est_chiffre(c)) {
      printf("%c", c);
      op_flag=false;
    }
    if (c=='.'){
      printf("%c",c);
    }
    if(c=='!'){
      printf("_%c",c);
      op_flag=false;
    }
    if (est_operateur(c)) {
      if (op_flag && (c=='+' || c=='-' || c=='^')){ //verifie si on est dans le cas d'un nombre négatif
        printf("%c",c);
        op_flag=false;
      }
      else{ 
        printf("_");
        while (!est_vide(p) && est_operateur(top(p)) && mio(c,top(p))) { // a chaque passage dans la boucle le caractère dépiler n'est pas une parenthèse ouvrante ni fermantte et la pile n'est pas vide
          printf("_%c_", top(p));
          depiler(p);
        }
        empiler(c, p);
        op_flag=true;
      }
    }
    if (c == '(') {
      empiler(c, p);
      op_flag=true;
    }
    if (c == ')') {
      while (!est_vide(p) && top(p) != '(') { // depile l'ensemble des operateur qui étaient entre parenthèse
        printf("_%c", top(p));
        depiler(p);
      }
      depiler(p);
      op_flag=false;
    }
    i++;
  }
  while (!est_vide(p) &&  top(p) != '(' && top(p) != ')') { // vide la pile une fois le passage en entier de l'expression
    printf("_%c", top(p));
    depiler(p);
  }
  freep(p);
}

int main(int argc, char *argv[]) {
  //char expr[] = "28+6*(32+5)";
  //itp(expr, strlen(expr));
  assert (argc > 1);
  int len=0;
  int max=10;
  char *expr = malloc((max+1)*sizeof(char));
  while (argv[1][len]!= '\0'){ // pour tout k < i argv[1][k] n'est pas le caractère sentinelle
    if (len >=max){
      max++;
      expr=realloc(expr,(max+1)*sizeof(char));
      }
    expr[len]=argv[1][len];
    len++;
  }
  expr[len]='\0';
  itp(expr,len);
  free(expr);
  return 0;
}
