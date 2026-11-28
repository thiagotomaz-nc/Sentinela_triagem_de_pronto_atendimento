#include "../models/LinkedListDropOutPatient.hpp"

LinkedListDropOutPatient::LinkedListDropOutPatient()
{
    this->noLinkedListDropOutPatient = nullptr;
    this->head = nullptr;
}

void LinkedListDropOutPatient::insertLinkedListDropOutPatient(Patient patient)
{
    NoLinkedListDropOutPatient *noLinkedListDropOutPatient = new NoLinkedListDropOutPatient();
    noLinkedListDropOutPatient->Patient = patient;
    noLinkedListDropOutPatient->nextNoLinkedListDropOutPatient = nullptr;

    if (isEmpty())
    {
        this->head = noLinkedListDropOutPatient;
    }
}

bool LinkedListDropOutPatient::isEmpty()
{
    return this->head == nullptr;
}

Patient LinkedListDropOutPatient::searchLinkedListDropOutPatientName(string namePatient) {
    //TODO fazer a pesquisa por nome e retornar o cliente
}
Patient LinkedListDropOutPatient::searchLinkedListDropOutPatientId(int idPatient) {
    //TODO realizar a pesquisa pelo id e retornar o cliente
}
bool LinkedListDropOutPatient::removeLinkedListDropOutPatientPatient(int idPatient) {
    //TODO remover pelo id e retornar verdadeiro ou falso
}

LinkedListDropOutPatient::~LinkedListDropOutPatient()
{
    if (!isEmpty())
    {
        while (this->head != nullptr)
        {
            NoLinkedListDropOutPatient *temp = this->head;
            this->head = this->head->nextNoLinkedListDropOutPatient;
            delete temp;
        }

        this->noLinkedListDropOutPatient = nullptr;

        cout << "Lista de desistencia destruida. Remetente: destrutor class [ QueuePatientCareHistory ]" << endl;
    }
}
