#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "BTree.h"
#include "List.h"
#include "Dict.h"
#include "bttraversals.h"





static void btInOrderTreeWalk(BTree *tree, BTNode *n, List *l) {
    
    if (btHasLeft(tree, n))
        btInOrderTreeWalk(tree, btLeft(tree, n), l);
    listInsertLast(l,(void *)btGetData(tree, n));
    if (btHasRight(tree, n))
        btInOrderTreeWalk(tree, btRight(tree, n), l);
}

static void btPreOrderTreeWalk(BTree *tree, BTNode *n, List *l) {
    listInsertLast(l,(void *)btGetData(tree, n));
    if (btHasLeft(tree, n))
        btPreOrderTreeWalk(tree, btLeft(tree, n), l);
    if (btHasRight(tree, n))
        btPreOrderTreeWalk(tree, btRight(tree, n), l);
}

static void btPostOrderTreeWalk(BTree *tree, BTNode *n, List *l) {
    if (btHasLeft(tree, n))
        btPostOrderTreeWalk(tree, btLeft(tree, n), l);
    if (btHasRight(tree, n))
        btPostOrderTreeWalk(tree, btRight(tree, n), l);
    listInsertLast(l,(void *)btGetData(tree, n));
}

List *btGetPreOrderData(BTree *tree)
{
    
    List *t=listCreate();
    BTNode *n=btRoot(tree);
    btPreOrderTreeWalk(tree, n, t);
    return t;
}

List *btGetInOrderData(BTree *tree)
{
    List *t=listCreate();
    BTNode *n=btRoot(tree);
    btInOrderTreeWalk(tree, n, t);
    return t;
}

List *btGetPostOrderData(BTree *tree)
{
    List *t=listCreate();
    BTNode *n=btRoot(tree);
    btPostOrderTreeWalk(tree, n, t);
    return t;
}

// Complexité de btFromTraversals: O(n)

// Remplacez les "..." par la complexité de btFromTraversals en fonction de n,
// le nombre de noeuds dans l'arbre. Ne modifiez rien d'autre sur la ligne 
// que les "...".


static void createBtRecursive(BTree *tree, ListNode **preNode, Dict *in, int indStart, int indEnd, BTNode *parent, int isLeft){
    if (indStart > indEnd || *preNode == NULL) {
        return;
    }
    
    //Racine est la première valeur de pre
    
    void *valRac=listGetData(*preNode);
    *preNode=listNext(*preNode);
    
    //Noeud actuel pour le remplissage
    BTNode *actual;
    //placer les noeuds
    if(parent==NULL){
        actual=btCreateRoot(tree,valRac);
    }else if(isLeft){
        actual=btInsertLeft(tree,parent,valRac);
    }else{
        actual=btInsertRight(tree,parent, valRac);
    }

    //Si simple noeud, inutile de continuer
    if(indStart==indEnd){
        return;
    }
    //Séparation liste in
    // Recherche du emplacement rac
    int racInd = (int)(size_t)dictSearch(in, valRac);

    //Appel récursif gauche puis droite
    createBtRecursive(tree, preNode, in,indStart,racInd-1, actual, 1);
    createBtRecursive(tree, preNode, in,racInd+1,indEnd, actual, 0);
    


}

BTree *btFromTraversals(List *pre, List *in)
{
    ListNode *preFirst=listHead(pre);
    int sizeIn =listSize(in);
    BTree *tree=btCreate();

    Dict *inDict= dictCreate(sizeIn);
    int i=0;
    for(ListNode *actual = listHead(in); actual!=NULL;actual=listNext(actual)){
        dictInsert(inDict, listGetData(actual),(void*)(size_t)i);
        i++;
    }
    createBtRecursive(tree,&preFirst,inDict,0,sizeIn-1,NULL, 0);

    dictFree(inDict);
    
    return tree;
}
