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
    this->arrayPositionId = new int[size];
    this->size = size;
    this->length = 0;
}

// metódo chamado para inserir um paciente na fila de prioridaden pela chegada
bool PriorityQueue::RegisterArrival(Patient patient)
{
    if (this->length > this->size - 1)
    {
        resizePacientesPriority();
    }

    this->priorityPatientArray[headHeap()] = patient;
    return true;
}
Patient PriorityQueue::consultNext()
{
    if (isEmpty())
    {
        return Patient();
    }

    return this->priorityPatientArray[0];
}

bool PriorityQueue::ReclassifyPatient()
{
    // TODO
    return false;
}

// metodo responsavel por Registrar Desistencia, REMNOVE do HEAP, adiciona na fila de desistencia;
bool PriorityQueue::RegisterWithdrawal()
{
    if (isEmpty())
    {
        return false;
    }

    for (int i = 0; i < this->length - 1; i++) //remove o primeiro e desloca os outros pra frente
    {
        this->priorityPatientArray[i] = this->priorityPatientArray[i + 1];
    }

    this->length--;
    return true;
}

// Reponsavel por remover o primeiro paciente do HEAP
bool PriorityQueue::removePatient()
{
    if (isEmpty()){
        cout << "Nenhum paciente na fila de prioridade"<<endl;
        return false;
    }

    for (int i = 0; i < this->length - 1; i++) // remove o primeiro e desloca os outros pra frente
    {
        this->priorityPatientArray[i] = this->priorityPatientArray[i + 1];
    }

    this->length--;

    return true;
}

// exibe todos os pacientes aguardando, na ordem em que seriam
//chamados, sem destruir o Heap.Sugestão : copiar o Heap e remover da cópia até esvaziá - la.
void PriorityQueue::ListWaitingQueue()
{
    cout << "\n-------------------------------------------------------------" << endl;
    cout << "Pacientes na fila de prioridades" << endl;
    cout << "-------------------------------------------------------------" << endl;
    if (isEmpty())
    {
        cout << "Nenhum Paciente na fila de prioridade" << this->length<<  endl;
        return;
    }

    Patient *copyArray = new Patient[this->length];

    for (size_t i = 0; i<this->length; i++){
        copyArray[i] = this->priorityPatientArray[i];
    }

    cout << " ID  |  NOME  |  IDADE  |  QUEIXA  |  PRIORIDADE  |  CHEGADA  |  PRONTUARIO  |  ESTAGIO" << endl;
    for (size_t i = 0; i < this->length; i++)
    {
        copyArray[i].showPatient();
    }
    cout << endl;

    delete[] copyArray;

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
    return this->length < 1;
}

void PriorityQueue::resizePacientesPriority()
{
    this->size = this->size + DEFAULT_SIZE_INCREASE;

    Patient *newArrayPriorityPatient = new Patient[this->size];
    int *newArrayPositionId = new int[this->size];

    for (size_t i = 0; i < this->length; i++)
    {
        newArrayPriorityPatient[i] = this->priorityPatientArray[i];
        newArrayPositionId[i] = this->arrayPositionId[i];
    }

    delete[] this->priorityPatientArray;
    delete[] this->arrayPositionId;

    this->priorityPatientArray = newArrayPriorityPatient;
    this->arrayPositionId = newArrayPositionId;
}

int PriorityQueue::headHeap()
{
    return (this->length-1) / 2;

}

void PriorityQueue::heapify()
{
    for (int parent = this->length / 2 - 1; parent >= 0; --parent) //loop de baixo pra cima
    {
        int current = parent;
        while (true)
        {
            int firstChild = current * 2 + 1;
            if (firstChild >= this->length)
            {
                break;
            }

            int bestChild = firstChild; //melhor filho começa como o primeiro filho
            int secondChild = firstChild + 1;

            //implementaçao da logica aqui:

        }
    }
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
    cout << " ID  |  NOME  |  IDADE  |  QUEIXA  |  PRIORIDADE  |  CHEGADA  |  PRONTUARIO  |  ESTAGIO" << endl;
    for (size_t i = 0; i < this->length; i++)
    {
        this->priorityPatientArray[i].showPatient();
    }
    cout << endl;
}

PriorityQueue::~PriorityQueue()
{
    if (this->priorityPatientArray != nullptr)
    {
        delete[] this->priorityPatientArray;
        this->priorityPatientArray = nullptr;
    }
    cout << "Fila de prioridade destruida com sucesso. Remetente: [ class PriorityQueue ]";
}
