#ifndef BST_Loket_H INCLUDED
#define BST_Loket_H INCLUDED
#include <iostream>
#include <string>
using namespace std;

struct infoloket {
    string idloket;
    string jenisloket;
    string statusloket;
};

typedef infoloket infotype;
typedef struct node *adrnode;

struct node {
    infotype info;
    adrnode left;
    adrnode right;
};

void createtree(adrnode &root);
adrnode allocate(infotype x);
void inserttree(adrnode &root, infotype x);
adrnode searchtree(adrnode root, string idloket);
adrnode findmintree(adrnode root);
adrnode findmaxtree(adrnode root);
void deletetree(adrnode &root, string idloket);
void inordertree(adrnode root);
void preordertree(adrnode root);
void postordertree(adrnode root);
int heighttree(adrnode root);
int countnodestree(adrnode root);

#endif

