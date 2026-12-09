#include "../models/QueuePatientCareHistory.hpp"

// implementação da classe QueuePatientCareHistory
QueuePatientCareHistory::QueuePatientCareHistory()
{
    this->head = nullptr;
    this->tail = nullptr;
    this->noQueuePatientCareHistory = nullptr;
    this->n_elements = 0;
}
int QueuePatientCareHistory::getN_elements()
{
    return this->n_elements;
}
void QueuePatientCareHistory::enqueue(Patient patient)
{

    NoQueuePatientCareHistory *newNoQueuePatientCareHistory = new NoQueuePatientCareHistory();
    newNoQueuePatientCareHistory->patient = patient;
    newNoQueuePatientCareHistory->nextHistoryPatient = nullptr; // inserção no final, o próximo sempre vai ser nulo

    if (isEmpty())
    {
        this->tail = this->head = newNoQueuePatientCareHistory;
    }
    else
    {
        this->tail->nextHistoryPatient = newNoQueuePatientCareHistory;
        this->tail = newNoQueuePatientCareHistory;
    }
    this->n_elements++;
}

void QueuePatientCareHistory::dequeue()
{
    if (isEmpty())
    {
        cout << " HISTORICO VAZIO " << endl;
        return;
    }

    NoQueuePatientCareHistory *temp = this->head;
    this->head = this->head->nextHistoryPatient;
    this->n_elements--;

    if (this->head == nullptr)
    {
        this->tail = nullptr;
    }

    delete temp;
}

bool QueuePatientCareHistory::isEmpty()
{
    return this->head == nullptr;
}

Patient QueuePatientCareHistory::getPeek()
{
    return this->tail->patient;
}
Patient *QueuePatientCareHistory::getPatient()
{
    return &this->tail->patient;
}

vector<Patient> QueuePatientCareHistory::getPatientsInCallOrder()
{
    vector<Patient> patients;
    NoQueuePatientCareHistory *current = this->head;

    while (current != nullptr)
    {
        patients.push_back(current->patient);
        current = current->nextHistoryPatient;
    }

    return patients;
}

void QueuePatientCareHistory::showQueuePatientCareHistory()
{
    cout << "HISTORICO DOS PACIANTES" << endl;
    NoQueuePatientCareHistory *aux = this->head;

    if (!isEmpty())
    {
        do
        {
            cout << aux->patient.getName() << endl;
            aux = aux->nextHistoryPatient;

        } while (aux != nullptr);

        return;
    }

    cout << "Histórico vazio!";
}

QueuePatientCareHistory::~QueuePatientCareHistory()
{

    if (!isEmpty())
    {
        while (this->head != nullptr)
        {
            NoQueuePatientCareHistory *temp = this->head;
            this->head = this->head->nextHistoryPatient;
            delete temp;
        }

        this->noQueuePatientCareHistory = nullptr;

        cout << "Historico destruido. Remetente: destrutor class [ QueuePatientCareHistory ]" << endl;
    }
}
