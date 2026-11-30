#ifndef _STACK_OF_ACTIONS_HPP_
#define _STACK_OF_ACTIONS_HPP_

#include "Shifts.hpp"
#include <list>
#include <string>
#include <iostream>

using namespace std;

typedef struct NoQueueAction
{
    Patient Patient;
    NoQueueAction *nextNoAction;
} NoQueueAction;

// unidade de saude
class LinkedListDropOutPatient
{

private:
    NoQueueAction *noQueueAction;
    NoQueueAction *top;
    int size;

public:
    LinkedListDropOutPatient();

    void undoLastAction();
    void push();
    void pop();
    bool isEmpty();
    Patient getPeek();
    int getSize();
    void showStackOfActions();

    ~LinkedListDropOutPatient();
};

#endif
