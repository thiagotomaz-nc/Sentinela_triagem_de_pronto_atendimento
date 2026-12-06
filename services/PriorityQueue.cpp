#include "../models/PriorityQueue.hpp"

// implementação da classe PriorityQueue
PriorityQueue::PriorityQueue()
{
}

// metódo chamado para inserir um paciente na fila de prioridaden pela chegada
bool PriorityQueue::RegisterArrival(Patient patient)
{
    this->priorityPatientArray.push_back(patient);
    // aqui chamamos o metodo de reordenar
    siftUp(&this->priorityPatientArray, getSize());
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
bool PriorityQueue::RegisterWithdrawal(int idClient)
{
    if (isEmpty())
    {
        return false;
    }

    // remover pelo indice = idCliente
    // verificar o indice no vetor auxiliar
    // pegar o paciente no vetor principal pelo indice armazenado no vetor auxiliar
    // Pegar o paciente obtido  e colocar na lista de desistencia
    // adicionar o ultimo paciente do vetor no lugar do paciente que foi removido;
    // Se o paciente movido tiver mais prioridade que o pai, ordenar para cima sift-Up;
    // Senão se o paciente movido tiver menos prioridade que os elementos filhos dele, ordenar para baixo sift-Down;
    return true;
}

// Reponsavel por remover o primeiro paciente do HEAP
bool PriorityQueue::removePatientBegin()
{
    if (isEmpty())
    {
        cout << "Nenhum paciente na fila de prioridade" << endl;
        return false;
    }

    this->priorityPatientArray[0] = this->priorityPatientArray.back();
    this->priorityPatientArray.pop_back();

    siftDown(&this->priorityPatientArray, getSize(), 0);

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
        cout << "Nenhum Paciente na fila de prioridade" << getSize() << endl;
        return;
    }

    vector<Patient> copyArray = this->priorityPatientArray;

    cout << "Total de " << copyArray.size() << " paciente(s)" << endl;

    cout << " ID  |  NOME  |  IDADE  |  QUEIXA  |  PRIORIDADE  |  CHEGADA  |  RECLASSIFICACAO  | ATENDIMENTO  |  PRONTUARIO  |  ESTAGIO" << endl;
    cout << "----------------------------------------------------------------------------------------------------------------------------" << endl;

    while (copyArray.size() > 0)
    {
        copyArray[0].showPatient();
        copyArray[0] = copyArray.back();
        copyArray.pop_back();
        // remoção no inicio deve ser chamado o heapifyDouwn para reorganizar o heap;
        siftDown(&copyArray, copyArray.size(), 0);
    }

    cout << endl;
}

int PriorityQueue::getSize()
{
    return this->priorityPatientArray.size();
}

bool PriorityQueue::isEmpty()
{
    return this->priorityPatientArray.empty();
}

int PriorityQueue::heapParentDad(int length)
{
    return (length - 1) / 2;
}

// corrigir subindo - caso um filho seja maior que o pai, o filho alterna valor com o pai
// inserção de pacientes
void PriorityQueue::siftUp(vector<Patient> *copyArray, int index)
{
    // TODO
    if (index < 1)
    {
        return;
    }

    // declementa 1 unidade para corresponder ao indice do vetor;
    index--;

    // enquanto o indice for maior que zero a prioridade do pai for maior que a do filho, efetua-se a troca;
    while (index > 0)
    {
        int indexDad = heapParentDad(index);

        Patient patient = copyArray->at(index);
        Patient dad = copyArray->at(indexDad);



        bool switchPatients = false;

        // 1.A.prioridade < B.prioridade(número menor = mais grave);
        if (patient.getPriority() < dad.getPriority())
        {

            switchPatients = true;
        }
        // 2. As prioridades são iguais e ...
        else if (patient.getPriority() == dad.getPriority())
        {
            // 2.1  A.chegada < B.chegada.
            if (patient.getArrival() < dad.getArrival())
            {

                switchPatients = true;
            }

            else if (patient.getArrival() == dad.getArrival())
            {
                // 2.2 A.id < B.id.
                if (patient.getId() < dad.getId())
                {

                    switchPatients = true;
                }
            }
        }

        if (switchPatients)
        {
            copyArray->at(index) = dad;
            copyArray->at(indexDad) = patient;
            index = indexDad;
            // AQUI VAI SER ALTEADO O VALOR DO INDICE PARA APONTAR PARA O VETOR PRINCIPAL;
        }
        else
        {
            break;
        }
    }
}

// Propagação para baixo - Pai altena valores com os seus filhos
// copyArray = vetor do heap, size = número de elementos ativos, index = nó a descer.
// remoção de pacientes no inicio
void PriorityQueue::siftDown(vector<Patient> *copyArray, int size, int index)
{
    if (size < 1)
    {
        return;
    }

    int indexMaximumPriorityPatient = index; // indice do vetor a ser conferido com os filhos, caso tenha
    int indexLeftSheet = 2 * index + 1;      // indice da esquerda
    int indexRightSheet = 2 * index + 2;     // filho da direita

    if (indexLeftSheet < size &&
        (copyArray->at(indexLeftSheet).getPriority() < copyArray->at(indexMaximumPriorityPatient).getPriority()
        || ((copyArray->at(indexLeftSheet).getPriority() == copyArray->at(indexMaximumPriorityPatient).getPriority()) && (copyArray->at(indexLeftSheet).getArrival() < copyArray->at(indexMaximumPriorityPatient).getArrival()))
        || ((copyArray->at(indexLeftSheet).getPriority() == copyArray->at(indexMaximumPriorityPatient).getPriority()) && copyArray->at(indexLeftSheet).getArrival() == copyArray->at(indexMaximumPriorityPatient).getArrival() && (copyArray->at(indexLeftSheet).getId() < copyArray->at(indexMaximumPriorityPatient).getId()))))
    {
        indexMaximumPriorityPatient = indexLeftSheet;
    }

    if (indexRightSheet < size &&
        (copyArray->at(indexRightSheet).getPriority() < copyArray->at(indexMaximumPriorityPatient).getPriority()
        || ((copyArray->at(indexRightSheet).getPriority() == copyArray->at(indexMaximumPriorityPatient).getPriority()) && (copyArray->at(indexRightSheet).getArrival() < copyArray->at(indexMaximumPriorityPatient).getArrival()))
        || ((copyArray->at(indexLeftSheet).getPriority() == copyArray->at(indexMaximumPriorityPatient).getPriority()) && copyArray->at(indexRightSheet).getArrival() == copyArray->at(indexMaximumPriorityPatient).getArrival() && (copyArray->at(indexRightSheet).getId() < copyArray->at(indexMaximumPriorityPatient).getId()))))
    {
        indexMaximumPriorityPatient = indexRightSheet;
    }

    if (indexMaximumPriorityPatient != index)
    { // realiza-se a troca do antigo paciente com maior prioridade pelo novo paciente com prioridade nova;

        //AQUI VAI SER ALTEADO O VALOR DO INDICE PARA APONTAR PARA O VETOR PRINCIPAL;

        Patient temp = copyArray->at(index);
        copyArray->at(index) = copyArray->at(indexMaximumPriorityPatient);
        copyArray->at(indexMaximumPriorityPatient) = temp;
        siftDown(copyArray, size, indexMaximumPriorityPatient); // realizar outro siftDown com o valor maior, para saber se existe alguma folha desordenada
    }
}

void PriorityQueue::priorityUpdate()
{
    // 1.receber o id do cliente por parametro
    // 2.pesquisar no vetor auxiliar - Id = Indice do vetor auxiliar
    // 3.pegar valor que esta no vetor auxiliar para acessar o valor de vetor de prioridade
    // 4.atualizo a prioridade da fila de prioridade

    // heapify();
}

void PriorityQueue::reclassifyWaitingPatients(int currentClock)
{
    for (Patient &patient : this->priorityPatientArray)
    {
        while (true)
        {
            int timeLimit;
            int nextPriority;

            switch (patient.getPriority())
            {
            case static_cast<int>(PriorityTimeColor::AZUL):
                timeLimit = static_cast<int>(PriorityTimeColor::AZUL);
                nextPriority = 4;
                break;
            case static_cast<int>(PriorityTimeColor::VERDE):
                timeLimit = static_cast<int>(PriorityTimeColor::VERDE);
                nextPriority = 3;
                break;
            case static_cast<int>(PriorityTimeColor::AMARELO):
                timeLimit = static_cast<int>(PriorityTimeColor::AMARELO);
                nextPriority = 2;
                break;
            case static_cast<int>(PriorityTimeColor::LARANJA):
                timeLimit = static_cast<int>(PriorityTimeColor::LARANJA);
                nextPriority = 1;
                break;
            default:
                timeLimit = 0;
                nextPriority = 0;
                break;
            }

            if (timeLimit == 0 || currentClock - patient.getTimeReclassification() < timeLimit)
            {
                break;
            }

            patient.setPriority(nextPriority);
            patient.setTimeReclassification(patient.getTimeReclassification() + timeLimit);
        }
    }

    for (int index = getSize() / 2 - 1; index >= 0; --index)
    {
        siftDown(&this->priorityPatientArray, getSize(), index);
    }
}

PriorityQueue::~PriorityQueue()
{
    cout << "Fila de prioridade destruida com sucesso. Remetente: [ class PriorityQueue ]";
}
