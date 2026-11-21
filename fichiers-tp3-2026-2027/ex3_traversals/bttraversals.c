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

// Complexité de btFromTraversals: O(...)

// Remplacez les "..." par la complexité de btFromTraversals en fonction de n,
// le nombre de noeuds dans l'arbre. Ne modifiez rien d'autre sur la ligne 
// que les "...".


static void createBtRecursive(BTree *tree, ListNode **preNode, List *in, BTNode *parent, int isLeft){
    if (listSize(in) == 0 ) {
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

    //Si simple noed, inutile de continuer
    if(listSize(in)==1){
        return;
    }
    //Séparation liste in
    List *listLeft=listCreate();
    List *listRight=listCreate();
    ListNode *parcActual=listHead(in);
    // Formation de la liste de gauche
    for (;parcActual!=NULL && valRac!=listGetData(parcActual);parcActual=listNext(parcActual)){
        listInsertLast(listLeft, listGetData(parcActual));
    }
    //passer une valeur
     if (parcActual != NULL) {
        parcActual = listNext(parcActual);
    }

    //liste droite
    for (;NULL!=parcActual;parcActual=listNext(parcActual)){
        listInsertLast(listRight, listGetData(parcActual));
    }

    //Appel récursif gauche puis droite
    createBtRecursive(tree, preNode, listLeft, actual, 1);
    createBtRecursive(tree, preNode, listRight, actual, 0);

    //Libération mem
    listFree(listLeft);
    listFree(listRight);
    


}

BTree *btFromTraversals(List *pre, List *in)
{
    ListNode *preFirst=listHead(pre);
    BTree *tree=btCreate();
    createBtRecursive(tree,&preFirst,in,NULL, 0);

    
    return tree;
}
