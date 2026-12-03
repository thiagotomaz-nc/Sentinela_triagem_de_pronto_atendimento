#ifndef _PriorityQueue_HPP_
#define _PriorityQueue_HPP_

#include <list>
#include "patient.hpp"
#include <iostream>

using namespace std;

#define DEFAULT_SIZE 5
#define DEFAULT_SIZE_INCREASE 5

// fila de prioridade (heap de pacientes)

class PriorityQueue
{
private:
    Patient *priorityPatientArray; // estrutura de dados dinâmica do array de pacientes (ponteiro)
    int *arrayPositionId;
    int size;   // Tamanho do vetor
    int length; // Comprimento da lista (numero de elementos armazenados)

public:
    PriorityQueue(int size = DEFAULT_SIZE);
    bool RegisterArrival(Patient patient);
    Patient consultNext();
    bool ReclassifyPatient();
    bool RegisterWithdrawal(); // Registrar Desistencia
    void ListWaitingQueue();   // Listar Fila de Espera

    bool removePatient();

    void setSize(int newSize);
    int getSize();
    void setLength(int newLength);
    int getLength();
    bool isEmpty();

    void resizePacientesPriority();

    int heapParentDad(int lenght);
    void heapify();
    void heapifyUp(Patient *copyArray, int length);
    void heapifyDown(Patient *copyArray, int length);
    void priorityUpdate();

    void showPatientsPriority();

    ~PriorityQueue();
};

#endif
