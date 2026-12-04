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

    this->priorityPatientArray[this->length++] = patient;
    // aqui chamamos o metodo de reordenar
    heapifyUp(this->priorityPatientArray, this->length-1);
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

    for (int i = 0; i < this->length - 1; i++) // remove o primeiro e desloca os outros pra frente
    {
        this->priorityPatientArray[i] = this->priorityPatientArray[i + 1];
    }

    this->length--;
    return true;
}

// Reponsavel por remover o primeiro paciente do HEAP
bool PriorityQueue::removePatient()
{
    if (isEmpty())
    {
        cout << "Nenhum paciente na fila de prioridade" << endl;
        return false;
    }

    this->priorityPatientArray[0] = this->priorityPatientArray[this->length - 1];
    this->length--;

    heapifyDown(this->priorityPatientArray, this->length);

    return true;
}

// exibe todos os pacientes aguardando, na ordem em que seriam
// chamados, sem destruir o Heap.Sugestão : copiar o Heap e remover da cópia até esvaziá - la.
void PriorityQueue::ListWaitingQueue()
{
    cout << "\n****************************************************************************************************************************" << endl;
    cout << "Pacientes na fila de prioridades" << endl;
    cout << "\n****************************************************************************************************************************" << endl;

    if (isEmpty())
    {
        cout << "Nenhum Paciente na fila de prioridade" << this->length << endl;
        return;
    }

    Patient *copyArray = new Patient[this->length];

    for (size_t i = 0; i < this->length; i++)
    {
        copyArray[i] = this->priorityPatientArray[i];
    }

    cout << " ID  |  NOME  |  IDADE  |  QUEIXA  |  PRIORIDADE  |  CHEGADA  |  RECLASSIFICACAO  | ATENDIMENTO  |  PRONTUARIO  |  ESTAGIO" << endl;
    cout << "----------------------------------------------------------------------------------------------------------------------------" << endl;
    int tempLength = this->length;

    while (tempLength > 0)
    {
        copyArray[0].showPatient();
        copyArray[0] = copyArray[--tempLength];
        // remoção no inicio deve ser chamado o heapifyDouwn para reorganizar o heap;
        heapifyUp(copyArray, tempLength);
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

int PriorityQueue::heapParentDad(int length)
{
    return (length - 1) / 2;
}

// a partir de um vetor desordenado, constrói-se uma heap de baixo para cima;
// vetor ficou desorganizado
void PriorityQueue::heapify()
{
    // Comeca no ultimo pai e segue ate a raiz.
    for (int dad = heapParentDad(this->length); dad >= 0; --dad)
    {
        int current = dad;

        while (true)
        {
            int leftSon = 2 * current + 1;
            int rightSon = 2 * current + 2;
            int urgent = current;

            // Se o filho esquerdo existir e tiver prioridade menor (mais urgente), ele passa a ser o mais urgente
            if (leftSon < this->length &&
                this->priorityPatientArray[leftSon].getPriority() <
                    this->priorityPatientArray[urgent].getPriority())
            {
                urgent = leftSon;
            }
            // Se o filho direito existir e tiver prioridade menor (mais urgente), ele passa a ser o mais urgente
            if (rightSon < this->length &&
                this->priorityPatientArray[rightSon].getPriority() <
                    this->priorityPatientArray[urgent].getPriority())
            {
                urgent = rightSon;
            }

            if (urgent == current)
            {
                break;
            }

            Patient temporary = this->priorityPatientArray[current];
            this->priorityPatientArray[current] = this->priorityPatientArray[urgent];
            this->priorityPatientArray[urgent] = temporary;

            current = urgent;
        }
    }
}

// propagação para cima - caso seja maior que o pai, o filho alterna valor com o pai caso
// inserção de pacientes
void PriorityQueue::heapifyUp(Patient *copyArray, int length)
{
    // TODO
    if (length < 1)
    {
        return;
    }
    // calcula-se o pai a partir do ultimo elemento inserido
    int indexDad = heapParentDad(length);

    // atribui-se o valor do pai e do filho em 2 variaveis
    Patient patientDad = copyArray[indexDad];
    Patient patientChieldren = copyArray[length];

    // enquanto o length for maior que zero a prioridade do pai for maior que a do filho, efetua-se a troca;
    while (length > 0 && patientDad.getPriority() > patientChieldren.getPriority())
    {

        copyArray[indexDad] = copyArray[length];
        copyArray[length] = patientDad;

        patientChieldren = copyArray[indexDad];

        length = indexDad;
        indexDad = heapParentDad(indexDad);

        patientDad = copyArray[indexDad];
    }
}

// Propagação para baixo - Pai altena valores com os seus filhos
// remoção de pacientes no inicio
void PriorityQueue::heapifyDown(Patient *copyArray, int length)
{
    if (length <= 1){
        return;
    }

    //pesquisei e começa assim mesmo pq a menor prioridade fica no topo (min-heap)
    int indexDad = 0;
    int indexLeft = 2 * indexDad + 1; // O elemento possui filho a esquerda? Se sim, é um pai, se não é o fim na folha.

    while (indexLeft < length)
    {

        int indexChildrenLeft = indexLeft;
        int indexChildrenRight = indexChildrenLeft + 1; // Corresponte a (i * 2) + 2

        if (indexChildrenRight < length && copyArray[indexChildrenRight].getPriority() < copyArray[indexChildrenLeft].getPriority()){
            indexChildrenLeft = indexChildrenRight;
        }

        if (copyArray[indexDad].getPriority() <= copyArray[indexChildrenLeft].getPriority()){
            break;
        }

        Patient temporary = copyArray[indexDad];
        copyArray[indexDad] = copyArray[indexChildrenLeft];
        copyArray[indexChildrenLeft] = temporary;

        if (copyArray == this->priorityPatientArray){
            int temporaryId = this->arrayPositionId[indexDad];
            this->arrayPositionId[indexDad] = this->arrayPositionId[indexChildrenLeft];
            this->arrayPositionId[indexChildrenLeft] = temporaryId;
        }

        indexDad = indexChildrenLeft;
    }
}

void PriorityQueue::priorityUpdate()
{
    // 1.receber o id do cliente por parametro
    // 2.pesquisar no vetor auxiliar - Id = Indice do vetor auxiliar
    // 3.pegar valor que esta no vetor auxiliar para acessar o valor de vetor de prioridade
    // 4.atualizo a prioridade da fila de prioridade
    if (this->length < 2)
    {
        return;
    }

    heapify();
}

void PriorityQueue::showPatientsPriority()
{
    cout << "\n****************************************************************************************************************************" << endl;
    cout << "Pacientes na fila de prioridades" << endl;
    cout << "\n****************************************************************************************************************************" << endl;

    if (isEmpty())
    {
        cout << "Nenhum Paciente na fila de prioridade" << endl;
        return;
    }

    cout << " ID  |  NOME  |  IDADE  |  QUEIXA  |  PRIORIDADE  |  CHEGADA  |  RECLASSIFICACAO  | ATENDIMENTO  |  PRONTUARIO  |  ESTAGIO" << endl;
    cout << "----------------------------------------------------------------------------------------------------------------------------" << endl;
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
