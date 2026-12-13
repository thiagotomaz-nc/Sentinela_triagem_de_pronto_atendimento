#ifndef _PriorityQueue_HPP_
#define _PriorityQueue_HPP_

#include <vector>
#include "patient.hpp"
#include <iostream>

using namespace std;

#define DEFAULT_SIZE_ARRAY_AUX 120
#define DEFAULT_SIZE_INCREASE 5

// fila de prioridade (heap de pacientes)

class PriorityQueue
{
private:
    vector<Patient> arrayPriorityPatient;
    int arrayAuxPositionId[DEFAULT_SIZE_ARRAY_AUX];

public:
    PriorityQueue();
    bool RegisterArrival(Patient patient); // Registrar chegada do Paciente
    Patient findPatientById(int idClient);
    Patient consultNext();
    bool ReclassifyPatient();
    Patient RegisterWithdrawal(int idClient); // Registrar Desistencia
    void ListWaitingQueue();               // Listar Fila de Espera - imprimir

    bool removePatientBegin();    // remover paciente com maio prioridade de atendimento
    bool removePatientAnywhere(); // rermover paciente em qualquer lugar da fila

    int getSize();
    bool isEmpty();

    int heapParentDad(int index);
    void siftUp(vector<Patient> *copyArray, int index);             // corrigir pai com filho
    void siftDown(vector<Patient> *copyArray, int size, int index, bool updateArrayAux); // corrigir descendo
    bool priorityUpdatePatient(int id, int newPriority);             // Atualizar a priodidade do paciente
    void priorityUpdatePatientTimeOfWainting(int newClock);         // Atualizar o tempo de espera de todos pacientes
    void reclassifyPriorityOfPatients(int currentClock);

    void optionSiftUpOrDown(int indexArrayPriority); // escolher se vai ser utilizado o siftUp ou siftDown
    


    ~PriorityQueue();
};

#endif
