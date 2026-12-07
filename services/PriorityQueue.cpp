#include "../models/PriorityQueue.hpp"

// implementação da classe PriorityQueue
PriorityQueue::PriorityQueue()
{
}

// metódo chamado para inserir um paciente na fila de prioridaden pela chegada
bool PriorityQueue::RegisterArrival(Patient patient)
{
    this->arrayPriorityPatient.push_back(patient);
    // aqui chamamos o metodo de reordenar


    this->arrayAuxPositionId[this->arrayPriorityPatient.back().getId()-1] = getSize()-1;

    siftUp(&this->arrayPriorityPatient, getSize()-1);
    return true;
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
    cout << "Pacientes na fila de prioridades" << endl;
    cout << "\n****************************************************************************************************************************" << endl;

    if (isEmpty())
    {
        cout << "Nenhum Paciente na fila de prioridade" << getSize() << endl;
        return;
    }

    vector<Patient> copyArray = this->arrayPriorityPatient;

    cout << "Total de " << copyArray.size() << " paciente(s)" << endl;

    cout << " ID  |  NOME  |  IDADE  |  QUEIXA  |  PRIORIDADE  |  CHEGADA  |  RECLASSIFICACAO  | ATENDIMENTO  |  PRONTUARIO  |  ESTAGIO" << endl;
    cout << "----------------------------------------------------------------------------------------------------------------------------" << endl;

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
    if (size < 1)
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
         ((copyArray->at(indexLeftSheet).getPriority() == copyArray->at(indexMaximumPriorityPatient).getPriority()) && copyArray->at(indexRightSheet).getArrival() == copyArray->at(indexMaximumPriorityPatient).getArrival() && (copyArray->at(indexRightSheet).getId() < copyArray->at(indexMaximumPriorityPatient).getId()))))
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
            this->arrayAuxPositionId[copyArray->at(indexMaximumPriorityPatient).getId() - 1] = index;
            this->arrayAuxPositionId[temp.getId() - 1] = indexMaximumPriorityPatient;
        }

        siftDown(copyArray, size, indexMaximumPriorityPatient, updateArrayAux); // realizar outro siftDown com o valor maior, para saber se existe alguma folha desordenada
    }
}

void PriorityQueue::priorityUpdatePatient(int id, int newPriority)
{
    int idIndex = id - 1;

    if (this->arrayAuxPositionId[idIndex] == -1)
    {
        cout << "Paciente inexistente na fila de prioridade";
        return;
    }
    else
    {
        cout << "Prioridade do Paciente com ID" + to_string(id) + " atualizada com sucesso." << endl;
    }

    cout << "Paciente com id: " << id << " - Com o valor de " << this->arrayAuxPositionId[idIndex] << endl;
    this->arrayPriorityPatient[this->arrayAuxPositionId[idIndex]].setPriority(newPriority);
    // cout << "Nome do paciente a ser atualizado a prioridade: " << this->arrayPriorityPatient[this->arrayAuxPositionId[idIndex]].getName() << " - com a nova prioridade: " << this->arrayPriorityPatient[this->arrayAuxPositionId[idIndex]].showPriority() << endl;
    //  1.receber o id do cliente por parametro
    //  2.pesquisar no vetor auxiliar - Id = Indice do vetor auxiliar
    //  3.pegar valor que esta no vetor auxiliar para acessar o valor de vetor de prioridade
    //  4.atualizo a prioridade da fila de prioridade
    cout << "COmparando o paciente " << this->arrayPriorityPatient[this->arrayAuxPositionId[idIndex]].getName() << " - " << this->arrayPriorityPatient[this->arrayAuxPositionId[idIndex]].getPriority();

    cout << " com  o pai " << this->arrayPriorityPatient[heapParentDad(this->arrayAuxPositionId[idIndex])].getName() << " - " << this->arrayPriorityPatient[heapParentDad(this->arrayAuxPositionId[idIndex])].getPriority();

    if (this->arrayPriorityPatient[this->arrayAuxPositionId[idIndex]].getPriority() < this->arrayPriorityPatient[heapParentDad(this->arrayAuxPositionId[idIndex])].getPriority())
    {
        siftUp(&this->arrayPriorityPatient, this->arrayAuxPositionId[idIndex]);
        cout << "Chamou o siftUP";
    }
    else
    {
        cout << "Chamou o siftDown";
        siftDown(&this->arrayPriorityPatient, getSize(), this->arrayAuxPositionId[idIndex], true);
    }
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
        patient.setTimeOfWaiting(
            currentClock - patient.getTimeReclassification());
    }

    for (int index = getSize() / 2 - 1; index >= 0; --index)
    {
        siftDown(&this->arrayPriorityPatient, getSize(), index, true);
    }
}

PriorityQueue::~PriorityQueue()
{
    cout << "Fila de prioridade destruida com sucesso. Remetente: [ class PriorityQueue ]";
}
