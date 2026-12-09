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
    else
    {
        NoLinkedListDropOutPatient *current = this->head;
        while (current->nextNoLinkedListDropOutPatient != nullptr)
        {
            current = current->nextNoLinkedListDropOutPatient;
        }
        current->nextNoLinkedListDropOutPatient = noLinkedListDropOutPatient;
    }
}

bool LinkedListDropOutPatient::isEmpty()
{
    return this->head == nullptr;
}

int LinkedListDropOutPatient::getSize()
{
    int size = 0;
    NoLinkedListDropOutPatient *current = this->head;
    while (current != nullptr)
    {
        size++;
        current = current->nextNoLinkedListDropOutPatient;
    }
    return size;
}

int LinkedListDropOutPatient::searchLinkedListDropOutPatientName(string namePatient)
{
    // TODO fazer a pesquisa por nome e retornar o id do paciente;
    return -1;
}
Patient LinkedListDropOutPatient::searchLinkedListDropOutPatientId(int idPatient)
{
    // TODO realizar a pesquisa pelo id e retornar o cliente
    return Patient();
}
bool LinkedListDropOutPatient::removeLinkedListDropOutPatient(int idPatient)
{
    // TODO remover pelo id e retornar verdadeiro ou falso
    return false;
}

void LinkedListDropOutPatient::showLinkedListDropOutAllPatients()
{
    cout << "\n-------------------------------------------------------------" << endl;
    cout << "Lista de Pacientes Desistentes" << endl;
    cout << "-------------------------------------------------------------" << endl;
    if (isEmpty()){
        cout << "Nenhum paciente na lista de desistente..."<< endl;
        return;
    }
    cout << " ID  |  NOME  |  IDADE  |  QUEIXA  |  PRIORIDADE  |  CHEGADA  |  PRONTUARIO  |  ESTAGIO" << endl;
    NoLinkedListDropOutPatient * aux = this->head;

    while (aux!=nullptr)
    {
        aux->Patient.showPatient();
        aux = aux->nextNoLinkedListDropOutPatient;
    }
    cout << endl;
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
