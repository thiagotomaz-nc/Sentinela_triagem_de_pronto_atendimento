#ifndef _QueuePatientCareHistory_HPP_
#define _QueuePatientCareHistory_HPP_

#include "patient.hpp"
#include "Shifts.hpp"
#include <iostream>
#include <vector>

using namespace std;

typedef struct NoQueuePatientCareHistory
{
    Patient patient;
    Shift *shift;
    NoQueuePatientCareHistory *nextHistoryPatient;
} NoQueuePatientCareHistory;

class QueuePatientCareHistory
{

private:
    NoQueuePatientCareHistory *head;
    NoQueuePatientCareHistory *tail;
    NoQueuePatientCareHistory *noQueuePatientCareHistory;

    int n_elements;

public:
    QueuePatientCareHistory();

    void enqueue(Patient patient);
    void dequeue();
    bool isEmpty();
    int getLength();

    Patient getPeek();
    Patient *getPatient();
    vector<Patient> getPatientsInCallOrder(); // verificar depois o que isso faz;
    void showQueuePatientCareHistory();

    ~QueuePatientCareHistory();
};

#endif
