#ifndef _QueuePatientCareHistory_HPP_
#define _QueuePatientCareHistory_HPP_

    #include "patient.hpp"
    #include <iostream>

    using namespace std;

    typedef struct NoQueuePatientCareHistory
    {
        Patient Patient;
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
        int getN_elements();

        Patient getPeek();
        void showQueuePatientCareHistory();

        ~QueuePatientCareHistory();
    };

#endif
