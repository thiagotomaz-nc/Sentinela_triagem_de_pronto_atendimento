#ifndef _DROP_OUT_PATIENT_LIST_HPP_
#define _DROP_OUT_PATIENT_LIST_HPP_

#include "Shifts.hpp"
#include <list>
#include <string>
#include <iostream>

using namespace std;

typedef struct NoLinkedListDropOutPatient
{
    Patient Patient;
    NoLinkedListDropOutPatient *nextNoLinkedListDropOutPatient;
} NoLinkedListDropOutPatient;

// lista Encadeada Cadastro Desistentes
class LinkedListDropOutPatient
{

private:
    NoLinkedListDropOutPatient *noLinkedListDropOutPatient;
    NoLinkedListDropOutPatient *head;

public:
    LinkedListDropOutPatient();

    void insertLinkedListDropOutPatient(Patient patient);
    int searchLinkedListDropOutPatientName(string namePatient);
    Patient searchLinkedListDropOutPatientId(int idPatient);
    bool removeLinkedListDropOutPatient(int idPatient);
    bool isEmpty();
    int getSize();

    void showLinkedListDropOutAllPatients();

    ~LinkedListDropOutPatient();
};

#endif
