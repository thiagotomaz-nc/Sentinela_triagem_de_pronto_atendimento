#ifndef _STACK_OF_ACTIONS_HPP_
#define _STACK_OF_ACTIONS_HPP_

#include "patient.hpp"
#include "../enuns/enumTypeActions.h"
#include <list>
#include <string>
#include <iostream>

using namespace std;

typedef struct NoQueueAction
{
    Patient Patient;
    TypeActions action;
    NoQueueAction *nextNoAction;
} NoQueueAction;

// unidade de saude
class StackOfActions
{

private:
    NoQueueAction *noQueueAction;
    NoQueueAction *top;
    int size;

public:
    StackOfActions();

    void push(Patient patient, TypeActions action); // adiciona o paciente e a ação
    NoQueueAction pop();                            // Retorno do topo o paciente e a ação;
    bool isEmpty();
    NoQueueAction getPeek(); // Topo da pilha sem remover da pilha;
    int getSize(); 
    void clear();

    ~StackOfActions();
};

#endif
