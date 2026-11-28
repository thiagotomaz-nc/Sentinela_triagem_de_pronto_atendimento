#include "../models/PriorityQueue.hpp"

// implementação da classe PriorityQueue
PriorityQueue::PriorityQueue(int size)
{
    if (size <= 0)
    {
        cerr << "# ERROR: invalid length";
        size = DEFAULT_SIZE;
    }

    this->priorityPatientArray = new Patient[size];
    this->size = size;
    this->length = 0;
}

// metódo chamado para inserir um paciente na fila de prioridade
bool PriorityQueue::RegisterArrival(Patient patient)
{
    if (this->length > this->size - 1)
    {
        resizePacientesPriority();
    }

    this->priorityPatientArray[this->length++] = patient;
    return true;
}
Patient PriorityQueue::consultNext()
{
    if (isEmpty())
    {
        // verificar o retorno aqui
    }

    return this->priorityPatientArray[0];
}

bool PriorityQueue::ReclassifyPatient()
{
    // TODO
}

bool PriorityQueue::RegisterWithdrawal()
{
    // TODO
}

list<PriorityQueue> PriorityQueue::ListWaitingQueue()
{
    // TODO
}

// acho que esse metodo nem vai precisar pois ja tem o resize;
void PriorityQueue::setSize(int newSize)
{
    if (newSize > 0 && newSize > this->size)
    {
        this->size = newSize;
    }
    else
    {
        cout << "O tamanho do do array da fila de prioridde deve ser maior que zero e que o tamanho atual do array [ " << this->size << " ]" << endl;
    }
}

int PriorityQueue::getSize()
{
    return this->size;
}

void PriorityQueue::setLength(int newLength)
{
    this->length = newLength;
}

int PriorityQueue::getLength()
{
    return this->length;
}
bool PriorityQueue::isEmpty()
{
    return this->length < 0;
}

void PriorityQueue::resizePacientesPriority()
{
    this->size = this->size + DEFAULT_SIZE_INCREASE;

    Patient *newArrayPriorityPatient = new Patient[this->size];

    for (size_t i = 0; i < this->length; i++)
    {
        newArrayPriorityPatient[i] = this->priorityPatientArray[i];
    }

    delete[] this->priorityPatientArray;
    this->priorityPatientArray = newArrayPriorityPatient;
}

void PriorityQueue::heapify()
{
    // TODO
}
void PriorityQueue::heapifyUp()
{
    // TODO
}
void PriorityQueue::heapifyDown()
{
    // TODO
}
void PriorityQueue::priorityUpdate()
{
    // TODO
}

void PriorityQueue::showPatientsPriority()
{
    cout << "\n-------------------------------------------------------------" << endl;
    cout << "Pacientes na fila de prioridades" << endl;
    cout << "-------------------------------------------------------------" << endl;
    if (isEmpty())
    {
        cout << "Nenhum Paciente na fila de prioridade" << endl;
        return;
    }
    for (size_t i = 0; i < this->length; i++)
    {
        cout << "Id: " << this->priorityPatientArray[i].getId() << endl;
        cout << "Nome: " << this->priorityPatientArray[i].getName() << endl;
        cout << "Idade: " << this->priorityPatientArray[i].getAge() << endl;
        cout << "Queixa : " << this->priorityPatientArray[i].getComplaint() << endl;
        if (this->priorityPatientArray[i].getPriority() == -1) //pacientes sem prioridade definida
        {
            cout << "Prioridade: sem classificacao" << endl;
        }
        else //proxima implementação. pacientes com prioridade definida
        {
            cout << "Prioridade: " << this->priorityPatientArray[i].getPriority() << endl;
        }
        cout << "Chegada : " << this->priorityPatientArray[i].getArrival() << endl;
        cout << "Medicamentos/prontuario : " << this->priorityPatientArray[i].getMedicalRecord() << endl;
        cout << "Estagio: " << this->priorityPatientArray[i].getStagePatient() << endl;

        cout << "\n-------------------------------------------------------------\n"
             << endl;
    }
}

PriorityQueue::~PriorityQueue()
{
    if (!isEmpty())
{
    delete[] this->priorityPatientArray;
    this->priorityPatientArray = nullptr;
    }
    cout << "Fila de prioridade destruida com sucesso. Remetente: [ class PriorityQueue ]";
}
