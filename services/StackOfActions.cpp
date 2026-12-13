#include "../models/StackOfActions.hpp"

StackOfActions::StackOfActions()
{
    this->noQueueAction = nullptr;
    this->top = nullptr;
    this->size = 0;
}


void StackOfActions::push(Patient patient, TypeActions action)
{
    NoQueueAction *noQueueAction = new NoQueueAction();
    noQueueAction->Patient = patient;
    noQueueAction->action = action;

    noQueueAction->nextNoAction = this->top;

    this->top = noQueueAction;

    this->size++;
}

NoQueueAction StackOfActions::pop()
{
    if (isEmpty())
    {
        cout << "Pilha de acoes vazia.\n\n";
        return;
    }

    NoQueueAction noQueueAction = *this->top;

    this->top = this->top->nextNoAction;
    this->size--;

    return noQueueAction;
}

bool StackOfActions::isEmpty()
{
    return this->size > 0;
}

NoQueueAction StackOfActions::getPeek()
{
    return *this->noQueueAction;
}

int StackOfActions::getSize()
{
    return this->size;
}

StackOfActions::~StackOfActions() {}
