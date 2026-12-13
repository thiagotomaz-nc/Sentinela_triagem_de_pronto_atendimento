#include "../models/PriorityQueue.hpp"

// implementação da classe PriorityQueue
PriorityQueue::PriorityQueue()
{
    for (int &position : this->arrayAuxPositionId)
    {
        position = -1;
    }
}

// metódo chamado para inserir um paciente na fila de prioridaden pela chegada
bool PriorityQueue::RegisterArrival(Patient patient)
{
    this->arrayPriorityPatient.push_back(patient);
    // aqui chamamos o metodo de reordenar

    this->arrayAuxPositionId[this->arrayPriorityPatient.back().getId() - 1] = getSize() - 1;

    siftUp(&this->arrayPriorityPatient, getSize() - 1);
    return true;
}

Patient PriorityQueue::findPatientById(int idClient)
{
    if (idClient < 1 || idClient > DEFAULT_SIZE_ARRAY_AUX)
    {
        return Patient();
    }

    int index = this->arrayAuxPositionId[idClient - 1];
    if (index < 0 || index >= getSize() || this->arrayPriorityPatient[index].getId() != idClient)
    {
        return Patient();
    }

    return this->arrayPriorityPatient[index];
}

Patient PriorityQueue::consultNext()
{
    if (isEmpty())
    {
        return Patient();
    }

    return this->arrayPriorityPatient[0];
}

bool PriorityQueue::ReclassifyPatient()
{
    // TODO
    return false;
}

// metodo responsavel por Registrar Desistencia, REMNOVE do HEAP, adiciona na fila de desistencia;
Patient PriorityQueue::RegisterWithdrawal(int idClient)
{
    if (idClient < 1 || idClient > DEFAULT_SIZE_ARRAY_AUX)
    {
        return Patient();
    }

    int index = this->arrayAuxPositionId[idClient - 1];
    if (index < 0 || index >= getSize() || this->arrayPriorityPatient[index].getId() != idClient)
    {
        return Patient();
    }

    Patient patient = this->arrayPriorityPatient[index];
    int lastIndex = getSize() - 1;
    if (index != lastIndex)
    {
        this->arrayPriorityPatient[index] = this->arrayPriorityPatient[lastIndex];
        this->arrayAuxPositionId[this->arrayPriorityPatient[index].getId() - 1] = index;
    }
    this->arrayPriorityPatient.pop_back();
    this->arrayAuxPositionId[idClient - 1] = -1;

    if (index < getSize())
    {
        optionSiftUpOrDown(index);
    }

    return patient;
}

// Decide se vai serefetuado um siftUp ou SiftDown
void PriorityQueue::optionSiftUpOrDown(int indexArrayPriority)
{
    // Se estiver na raiz, só pode descer.
    if (indexArrayPriority == 0)
    {
        siftDown(&this->arrayPriorityPatient, getSize(), indexArrayPriority, true);
        return;
    }

    int indexDad = heapParentDad(indexArrayPriority);

    Patient patient = this->arrayPriorityPatient[indexArrayPriority];
    Patient dad = this->arrayPriorityPatient[indexDad];

    bool switchPatients = false;

    if (patient.getPriority() < dad.getPriority())
    {
        switchPatients = true;
    }
    else if (patient.getPriority() == dad.getPriority())
    {
        if (patient.getArrival() < dad.getArrival())
        {
            switchPatients = true;
        }
        else if (patient.getArrival() == dad.getArrival())
        {
            if (patient.getId() < dad.getId())
            {
                switchPatients = true;
            }
        }
    }

    if (switchPatients)
    {
        siftUp(&this->arrayPriorityPatient, indexArrayPriority);
    }
    else
    {
        siftDown(&this->arrayPriorityPatient, getSize(), indexArrayPriority, true);
    }
}

// Reponsavel por remover o primeiro paciente do HEAP
bool PriorityQueue::removePatientBegin()
{
    if (isEmpty())
    {
        cout << "Nenhum paciente na fila de prioridade" << endl;
        return false;
    }
    this->arrayAuxPositionId[this->arrayPriorityPatient[0].getId() - 1] = -1;
    this->arrayPriorityPatient[0] = this->arrayPriorityPatient.back();
    this->arrayPriorityPatient.pop_back();

    siftDown(&this->arrayPriorityPatient, getSize(), 0, true);

    return true;
}

// exibe todos os pacientes aguardando, na ordem em que seriam
// chamados, sem destruir o Heap.Sugestão : copiar o Heap e remover da cópia até esvaziá - la.
void PriorityQueue::ListWaitingQueue()
{
    cout << "\n****************************************************************************************************************************" << endl;
    cout << "PACIENTES NA FILA DE PRIORIDADES" << endl;
    cout << "****************************************************************************************************************************" << endl;

    if (isEmpty())
    {
        cout << "Nenhum Paciente na fila de prioridade"  << endl;
        cout << "\nxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n"<< endl;
        return;
    }

    vector<Patient> copyArray = this->arrayPriorityPatient;

    cout << "Total de " << copyArray.size() << " paciente(s)" << endl;

    copyArray[0].headShowPatient();

    while (copyArray.size() > 0)
    {
        copyArray[0].showPatient();
        copyArray[0] = copyArray.back();
        copyArray.pop_back();
        // remoção no inicio deve ser chamado o heapifyDouwn para reorganizar o heap;
        siftDown(&copyArray, copyArray.size(), 0, false);
    }

    cout << endl;
}

int PriorityQueue::getSize()
{
    return this->arrayPriorityPatient.size();
}

bool PriorityQueue::isEmpty()
{
    return this->arrayPriorityPatient.empty();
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

            // AQUI VAI SER ALTEADO O VALOR DO INDICE PARA APONTAR PARA O VETOR PRINCIPAL;
            // Sempre vai ser 2 alterações na troca das posições, o index (indice do paciente) passa a apontar para o pai e o pai agora aponta para o indice do paciente;
            this->arrayAuxPositionId[dad.getId() - 1] = index;
            this->arrayAuxPositionId[patient.getId() - 1] = indexDad;

            index = indexDad;
            // cout << "\nTrocou: indice do paciente: " << this->arrayAuxPositionId[dad.getId() - 1] << " Indice posterior: " << this->arrayAuxPositionId[patient.getId() - 1] << endl;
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
void PriorityQueue::siftDown(vector<Patient> *copyArray, int size, int index, bool updateArrayAux)
{
    if (size < 2)
    {
        return;
    }

    int indexMaximumPriorityPatient = index; // indice do vetor a ser conferido com os filhos, caso tenha
    int indexLeftSheet = 2 * index + 1;      // indice da esquerda
    int indexRightSheet = 2 * index + 2;

    if (indexLeftSheet < size &&
        (copyArray->at(indexLeftSheet).getPriority() < copyArray->at(indexMaximumPriorityPatient).getPriority() ||
         ((copyArray->at(indexLeftSheet).getPriority() == copyArray->at(indexMaximumPriorityPatient).getPriority()) &&
          (copyArray->at(indexLeftSheet).getArrival() < copyArray->at(indexMaximumPriorityPatient).getArrival())) ||
         ((copyArray->at(indexLeftSheet).getPriority() == copyArray->at(indexMaximumPriorityPatient).getPriority()) && copyArray->at(indexLeftSheet).getArrival() == copyArray->at(indexMaximumPriorityPatient).getArrival() && (copyArray->at(indexLeftSheet).getId() < copyArray->at(indexMaximumPriorityPatient).getId()))))
    {
        indexMaximumPriorityPatient = indexLeftSheet;
    }

    if (indexRightSheet < size &&
        (copyArray->at(indexRightSheet).getPriority() < copyArray->at(indexMaximumPriorityPatient).getPriority() ||
         ((copyArray->at(indexRightSheet).getPriority() == copyArray->at(indexMaximumPriorityPatient).getPriority()) &&
          (copyArray->at(indexRightSheet).getArrival() < copyArray->at(indexMaximumPriorityPatient).getArrival())) ||
         ((copyArray->at(indexRightSheet).getPriority() == copyArray->at(indexMaximumPriorityPatient).getPriority()) && copyArray->at(indexRightSheet).getArrival() == copyArray->at(indexMaximumPriorityPatient).getArrival() && (copyArray->at(indexRightSheet).getId() < copyArray->at(indexMaximumPriorityPatient).getId()))))
    {
        indexMaximumPriorityPatient = indexRightSheet;
    }

    if (indexMaximumPriorityPatient != index)
    { // realiza-se a troca do antigo paciente com maior prioridade pelo novo paciente com prioridade nova;
      // cout << "COMPARANDO " << copyArray->at(indexMaximumPriorityPatient).getName() << " COM  " << copyArray->at(index).getName() << endl; // filho da direita

        // AQUI VAI SER ALTEADO O VALOR DO INDICE PARA APONTAR PARA O VETOR PRINCIPAL;

        Patient temp = copyArray->at(index);
        copyArray->at(index) = copyArray->at(indexMaximumPriorityPatient);
        copyArray->at(indexMaximumPriorityPatient) = temp;

        // AQUI VAI SER ALTEADO O VALOR DO INDICE PARA APONTAR PARA O VETOR PRINCIPAL;
        // Sempre vai ser 2 alterações na troca das posições, o index (indice do paciente) passa a apontar para o pai e o pai agora aponta para o indice do paciente;
        if (updateArrayAux)
        {
            this->arrayAuxPositionId[copyArray->at(index).getId() - 1] = index;
            this->arrayAuxPositionId[copyArray->at(indexMaximumPriorityPatient).getId() - 1] = indexMaximumPriorityPatient;
        }

        siftDown(copyArray, size, indexMaximumPriorityPatient, updateArrayAux); // realizar outro siftDown com o valor maior, para saber se existe alguma folha desordenada
    }
}

bool PriorityQueue::priorityUpdatePatient(int id, int newPriority)
{
    if (id < 1 || id > DEFAULT_SIZE_ARRAY_AUX || newPriority < 1 || newPriority > 5)
    {
        return false;
    }

    int index = this->arrayAuxPositionId[id - 1];
    if (index < 0 || index >= getSize() || this->arrayPriorityPatient[index].getId() != id)
    {
        return false;
    }

    this->arrayPriorityPatient[index].setPriority(newPriority);

    // função que escolhe qual o ordenamento deve ser feito;
    optionSiftUpOrDown(index);
    cout << "Prioridade do Paciente com ID " << id << " atualizada com sucesso." << endl;
    return true;
}

// atualizar o tempo de espera de todos os pacientes
void PriorityQueue::priorityUpdatePatientTimeOfWainting(int newClock)
{
    for (Patient &patient : this->arrayPriorityPatient)
    {
        patient.setTimeOfWaiting(newClock - patient.getTimeReclassification());
    }
}
void PriorityQueue::reclassifyPriorityOfPatients(int currentClock)
{
    // percorre todo os paciente do vetor, por referencia, para atualizar as prioridades dos pacientes cujo o tempo de espera estorou, resetando a contagem dos que atualizaram o tempo;
    // A prioridade emergencia não é atualizado
    for (Patient &patient : this->arrayPriorityPatient)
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
            default:
                timeLimit = 0;
                nextPriority = 0;
                break;
            }

            if (timeLimit == 0 || currentClock - patient.getTimeReclassification() < timeLimit+1)
            {
                break;
            }

            patient.setPriority(nextPriority);
            patient.setTimeReclassification(patient.getTimeReclassification() + timeLimit + 1);
            cout << "\n ALERTA: Paciente: "<< patient.getName()<< " seu limite de tempo de espera excedeu, sua prioridade foi atualizada para "<< patient.showPriority() << endl;
        }

        patient.setTimeOfWaiting(
            currentClock - patient.getTimeReclassification());
    }

    // O que esse trecho de código faz?
    for (int index = getSize() / 2 - 1; index >= 0; --index)
    {
        siftDown(&this->arrayPriorityPatient, getSize(), index, true);
    }
}

PriorityQueue::~PriorityQueue()
{
    cout << "Fila de prioridade destruida com sucesso. Remetente: [ class PriorityQueue ]\n";
}
