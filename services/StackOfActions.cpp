#include "../models/StackOfActions.hpp"

StackOfActions::StackOfActions()
{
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
        return NoQueueAction{};
    }

    NoQueueAction noQueueAction = *this->top;
    NoQueueAction *removedAction = this->top;
    this->top = removedAction->nextNoAction;
    delete removedAction;
    this->size--;
    noQueueAction.nextNoAction = nullptr;

    return noQueueAction;
}

bool StackOfActions::isEmpty()
{
    return this->top == nullptr;
}

NoQueueAction StackOfActions::getPeek()
{
    if (isEmpty())
    {
        cout << "Pilha de acoes vazia.\n\n";
        return NoQueueAction{};
    }

    return *this->top;
}

int StackOfActions::getSize()
{
    return this->size;
}

void StackOfActions::clear()
{
    while (!isEmpty())
    {
        pop();
    }
}

StackOfActions::~StackOfActions()
{
    clear();
}
