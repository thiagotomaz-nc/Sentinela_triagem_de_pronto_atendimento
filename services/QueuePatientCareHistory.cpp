#include "../models/QueuePatientCareHistory.hpp"

// implementação da classe QueuePatientCareHistory
QueuePatientCareHistory::QueuePatientCareHistory()
{
    this->head = nullptr;
    this->tail = nullptr;
    this->noQueuePatientCareHistory = nullptr;
    this->n_elements = 0;
}
int QueuePatientCareHistory::getLength()
{
    return this->n_elements;
}
void QueuePatientCareHistory::enqueue(Patient patient, Shift *shift)
{

    NoQueuePatientCareHistory *newNoQueuePatientCareHistory = new NoQueuePatientCareHistory();
    newNoQueuePatientCareHistory->patient = patient;
    newNoQueuePatientCareHistory->shift = shift;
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

void QueuePatientCareHistory::showQueuePatientCareHistoryShift(string shiftName)
{
    cout << "\n\n****************************************************************************************************************************" << endl;
    cout << "HISTORICO DOS PACIENTES POR PLANTAO" << endl;
    cout << "****************************************************************************************************************************" << endl;
    NoQueuePatientCareHistory *aux = this->head;

    if (!isEmpty())
    {
        aux->patient.headShowPatient();

        do
        {
            // o compare retorna 0 se ambas as strings forem iguais;
            if (aux->shift->getShiftName().compare(shiftName) == 0)
            {
                aux->patient.showPatient();
            }
            aux = aux->nextHistoryPatient;

        } while (aux != nullptr);

        cout << "\n\n";

        return;
    }

    cout << "-----------------------------------------------------" << endl;
    cout << "xXx - Historico de paciente vazio - xXx \n\n";
}

void QueuePatientCareHistory::searchPatientHistory(string namePatient)
{
    cout << "\n\n****************************************************************************************************************************" << endl;
    cout << "HISTORICO DO PACIENTE " << namePatient << endl;
    cout << "*****************************************************************************************************************************" << endl;
    NoQueuePatientCareHistory *aux = this->head;

    if (!isEmpty())
    {
        aux->patient.headShowPatient();

        do
        {
            // O compare retorna 0 se ambas as strings forem iguais;
            if (aux->patient.getName().compare(namePatient) == 0)
            {
                cout << "Plantao: " << aux->shift->getShiftName() << endl;
                aux->patient.showPatient();
            }
            aux = aux->nextHistoryPatient;

        } while (aux != nullptr);

        cout << "\n\n";

        return;
    }

    cout << "-----------------------------------------------------" << endl;
    cout << "*** - Paciente [ " << namePatient << " ] nao possui nenhuma consulta - ***  \n\n";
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
