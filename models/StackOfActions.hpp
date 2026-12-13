#ifndef _STACK_OF_ACTIONS_HPP_
#define _STACK_OF_ACTIONS_HPP_

#include "patient.hpp"
#include "enumTypeActions.h"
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

    NoQueueAction undoLastAction();
    void push(Patient patient, TypeActions action);
    void pop();
    bool isEmpty();
    Patient getPeek();
    int getSize();
    
    void showStackOfActions();

    ~StackOfActions();
};

#endif
