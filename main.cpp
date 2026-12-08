#include "models/EmergencyCareUnit.hpp"
#include "models/Shifts.hpp"
#include "models/MedicalCare.hpp"
#include "models/patient.hpp"
#include "models/PriorityQueue.hpp"
#include "models/QueuePatientCareHistory.hpp"
#include "models/LinkedListDropOutPatient.hpp"

#include <iostream>
#include <vector>
#include "enuns/enumPriorityTimeColor.h"

using namespace std;

// menus
void menuShift(EmergencyCareUnit *healthUnit);
void menuMedicalCare(EmergencyCareUnit *healthUnit, PriorityQueue *priorityQueue, MedicalCare *medicalCare, QueuePatientCareHistory *queuePatientCareHistory);
void menuPatientReclassifyPriority(PriorityQueue &filam, int &proximoId);
void menuRegisterWithdrawal(PriorityQueue &fila, int &proximoId, LinkedListDropOutPatient &linkedListDropOutPatient);

// FUNCOES
void shiftRegister(EmergencyCareUnit *healthUnit, int horarioInicio, int horarioFinal, string nameShift);
void shiftAdvancedClock(EmergencyCareUnit *healthUnit, PriorityQueue &priorityQueue);

// configurações
void deleteTerminal();
void menuDividers();
void messagesSucess(string messsage);
void messagesErrorsWarning(string messsage);

int main()
{
    bool repeat = true;
    int response = 0;
    EmergencyCareUnit healthUnit; // todos os plantões estão concentrados nessa classe;
    PriorityQueue fila;
    MedicalCare medicalCare;
    LinkedListDropOutPatient linkedListDropOutPatient;
    QueuePatientCareHistory queuePatientCareHistory;
    int proximoId = 1; // atualizar conforme os cadastros

    cout
        << endl;

    // criar um order, através dos produtos, podendo inclusive cadastrar novos produtos, editar, excluir (desativas), consultar
    do
    {
        cout << "\n MENU DE TRIAGEM " << healthUnit.getNameEmergencyCareUnit() << " | " << ((!healthUnit.isEmpty() && healthUnit.getShiftLast().getShiftStatus()) ? healthUnit.getShiftLast().getShiftName() + " [ relogio: " + to_string(healthUnit.getShiftLast().getShiftClock()) + " min. ]" : "Sem plantao cadastrado") << endl;
        cout << "**********************************************************" << endl;
        cout << "1 - Plantao" << endl;
        cout << "2 - Cadastrar Paciente" << endl;
        cout << "3 - Atualizar prioridade do Paciente" << endl;
        cout << "\n4 - Fila de Espera" << endl;
        cout << "5 - Proximo da fila" << endl;
        cout << "6 - Registrar desistencia" << endl;
        cout << "7 - Desfazer ultima acao\n"
             << endl;
        cout << "8 - Atendimento" << endl;
        cout << "9 - Avancar o Relogio" << endl;
        cout << "10 - Limpar terminal" << endl;
        cout << "11 - Sair do sistema" << endl;
        cout << "----------------------------------------------" << endl;
        cout << "Digite a opcao desejada: ";
        cin >> response;

        switch (response)
        {
        case 1:
            menuShift(&healthUnit);
            break;
        case 2:
        {
            if (healthUnit.isEmpty()) // obrigatorio cadastrar um plantao para cadastrar paciente
            {
                messagesErrorsWarning("Nao ha plantao em andamento. Cadastre um Plantao abaixo antes de iniciar");
                continue;
            }
            else if (healthUnit.getShiftLast().getShiftStatus())
            {
                cout << "\n**********************************************************" << endl;
                cout << "Menu - Dados do paciente" << endl;
                cout << "**********************************************************" << endl;
                string nome;
                string queixa;
                int idade;
                int prioridade;

                cin.ignore();

                cout << "Nome: ";
                getline(cin, nome);

                cout << "Idade: ";
                cin >> idade;

                if (idade <= 0)
                {
                    messagesErrorsWarning("Idade invalida.");
                    break;
                }
                cin.ignore();
                cout << "Queixa: ";
                getline(cin, queixa); // para palavras com espaço, exemplo: dor de cabeça

                while (true)
                {
                    cout << "---------------------------------------------- " << endl;
                    cout << "Lista de prioridades: " << endl;
                    cout << "1 - Emergencia [Vermelho]" << endl;
                    cout << "2 - Muito urgente [Laranja] " << endl;
                    cout << "3 - Urgente [Amarelo]" << endl;
                    cout << "4 - Pouco urgente [Verde] " << endl;
                    cout << "5 - Nao urgente [Azul]" << endl;
                    cout << "---------------------------------------------- " << endl;
                    cout << "informe a prioridade do paciente: ";
                    cin >> prioridade;

                    if (prioridade > 0 && prioridade < 6)
                    {

                        break;
                    }
                    else
                    {
                        messagesErrorsWarning("A prioridade deve esta entre 0 e 5.");
                    }
                }

                // para palavras com espaço, exemplo: dor de cabeça
                Patient paciente(
                    proximoId++,
                    nome,
                    idade,
                    queixa,
                    healthUnit.getShiftLast().getShiftClock(), // para a chegada, no momento (implementar depois)
                    StageOfPatientCare::FILA_PRIORIDADE);

                paciente.setPriority(prioridade);

                fila.RegisterArrival(paciente);

                messagesSucess("Pacinente " + paciente.getName() + " com prioridade [ " + paciente.showPriority() + " ] cadastrado com sucesso. Aguarde atendimento...");

                // shift.AdvanceClock(1);
                fila.ListWaitingQueue();
            }
            else
            {
                messagesErrorsWarning("Nao ha plantao ativo. Ative um Plantao para continuar o cadastro de paciente!");
                continue;
            }

            break;
        }
        case 3:
            menuPatientReclassifyPriority(fila, proximoId);
            break;
        case 4:
            fila.ListWaitingQueue();
            break;
        case 5:
        {
            Patient patient = fila.consultNext();
            if (patient.getId() > -1)
            {
                cout << "\n";
                patient.headShowPatient();
                patient.showPatient();
            }
            else
            {
                messagesErrorsWarning("Nao existem paciente na fila.");
            }
            break;
        }
        case 6:
            menuRegisterWithdrawal(fila, proximoId, linkedListDropOutPatient);
            break;
        case 7:
            cout << "Ainda nao implementando" << endl;
            break;
        case 8:
        {
            menuMedicalCare(&healthUnit, &fila, &medicalCare, &queuePatientCareHistory);
            break;
        }

        case 9:
        {
            if (!healthUnit.isEmpty() && healthUnit.getShiftLast().getShiftStatus())
            {
                shiftAdvancedClock(&healthUnit, fila);
            }
            else
            {
                messagesErrorsWarning("Nenhum plantao iniciado, por favor inicie um plantao, opcao 1.");
            }

            break;
        }
        case 10:
            deleteTerminal();
            break;
        case 11:
            repeat = false;
            break;
        default:
            messagesErrorsWarning("Opcao invalida! Tente novamente.");
            continue;
        }
    } while (repeat);

    return 0;
}
// =======================================================
// MENU CADASTRAR plantões
// =======================================================
void menuShift(EmergencyCareUnit *healthUnit)
{
    bool repeat = true;
    int option = -1;
    Shift shift;

    do
    {
        cout << "**********************************************************" << endl;
        cout << "\n SubMenu Plantao | " << ((!healthUnit->isEmpty() && healthUnit->getShiftLast().getShiftStatus()) ? healthUnit->getShiftLast().getShiftName() + " [relogio:" + to_string(healthUnit->getShiftLast().getShiftClock()) + " min.] " : " Sem plantao cadastrado ") << endl;
        cout << "**********************************************************" << endl;
        cout << "1 - Iniciar Plantao Padrao (0 a 360 minutos)" << endl;
        cout << "2 - Finalizar ultimo Plantao" << endl;
        cout << "3 - Vizualizar relatorio do plantao" << endl;
        cout << "4 - Vizualizar relatorio parcial deste plantao" << endl;
        cout << "5 - Voltar ao menu anterior" << endl;
        cout << "----------------------------------------------" << endl;
        cout << "\nDigite a opcao desejada: ";
        cin >> option;

        deleteTerminal();

        cout << "**********************************************************" << endl;
        cout << "SubMenu - Cadastrar plantao" << endl;
        cout << "**********************************************************" << endl;

        switch (option)
        {
        case 1:
        {
            if (!healthUnit->isEmpty() && healthUnit->getShiftLast().getShiftStatus())
            {
                messagesErrorsWarning("Plantao (" + healthUnit->getShiftLast().getShiftName() + ") em andamento. Inicio plantao: [ " + to_string(healthUnit->getShiftLast().getShiftStartTime()) + " ] minutos - fim previsto: [ " + to_string(healthUnit->getShiftLast().getShiftEndTime()) + " ] minutos\nImpossivel iniciar outro plantao antes de encerrar o anterior.");
                break;
            }

            // horarios de padrao
            int horarioInicio = 0;
            int horarioFim = 360;

            string nomePlantao = "Plantao " + to_string(healthUnit->getCountListShifts() + 1);

            shiftRegister(healthUnit, horarioInicio, horarioFim, nomePlantao);
            repeat = false;
            break;
        }

        case 2:
            deleteTerminal();
            if (!healthUnit->isEmpty() && !healthUnit->getShiftLast().getShiftStatus())
            {
                messagesErrorsWarning("Nao ha plantao em andamento para finalizar.");
                break;
            }

            healthUnit->getShiftLast().shiftClose();
            messagesSucess("Plantao (" + healthUnit->getShiftLast().getShiftName() + ") finalizado com sucesso.");
            break;
        case 3:
            cout << "Ainda não implementado - pode ser implementado nas classes plantao, historico, atendimento";
            break;
        case 4:
            cout << "Ainda não implementado - pode ser implementado nas classes plantao, historico, atendimento";
            break;
        case 5:
            deleteTerminal();
            repeat = false;
            break;

        default:
            break;
        }

    } while (repeat);
}

void shiftAdvancedClock(EmergencyCareUnit *healthUnit, PriorityQueue &priorityQueue)
{
    bool response = true;
    int option = -1;

    if (healthUnit->getShiftLast().getShiftClock() > healthUnit->getShiftLast().getShiftEndTime())
    {
        messagesErrorsWarning("O tempo expirou, por favor feche esse pantlao e inicie outro!");
        response = false;
    }

    while (response)
    {
        cout << "\n******************************************************************************************************" << endl;
        cout << "SubMenu Avancar relogio " << endl;
        cout << "******************************************************************************************************" << endl;
        cout << "Digite o total de minutos que deseja avancar o relogio ou digite zero para voltar ao menu anterior >>> " << endl;
        cin >> option;

        if (option > 0)
        {
            healthUnit->getShiftLast().AdvanceClock(option);

            // o ideal seria um for, para sicronizar os pacientes a cada interação de 1 minuto;
            priorityQueue.priorityUpdatePatientTimeOfWainting(healthUnit->getShiftLast().getShiftClock());

            priorityQueue.reclassifyPriorityOfPatients(healthUnit->getShiftLast().getShiftClock());

            messagesSucess("Hora atual [ " + to_string(healthUnit->getShiftLast().getShiftClock()) + " ] minutos. Adicionado ( +" + to_string(option) + " ) minutos. ");
            response = false;
        }
        else if (option < 0)
        {
            messagesErrorsWarning("Por favor, digite um valor a partir de 1 minuto. Tente novamente!");
            continue;
        }
        else
        {
            response = false;
        }
    }
}

void shiftRegister(EmergencyCareUnit *healthUnit, int horarioInicio, int horarioFim, string nameShift)
{

    // sobrescreve os horarios
    Shift shift;
    shift.setShiftStartTime(horarioInicio);
    shift.setShiftEndTime(horarioFim);

    shift.setShiftName(nameShift);
    shift.shiftToStart();

    healthUnit->AddListShifts(shift);

    deleteTerminal();

    messagesSucess(
        "O (" + healthUnit->getShiftLast().getShiftName() + ") foi iniciado com sucesso em " + healthUnit->getShiftLast().getShiftDateBR() +
        ". Inicio: " + to_string(healthUnit->getShiftLast().getShiftStartTime()) +
        " minutos; fim: " + to_string(healthUnit->getShiftLast().getShiftEndTime()) + " minutos.");
}

// =======================================================
// MENU ATENDIMENTOS
// =======================================================
void menuMedicalCare(EmergencyCareUnit *healthUnit, PriorityQueue *priorityQueue, MedicalCare *medicalCare, QueuePatientCareHistory *queuePatientCareHistory)
{
    // criar um order, através dos produtos, podendo inclusive cadastrar novos produtos, editar, excluir (desativas), consultar
    bool repeat = true;
    int response = 0;

    do
    {
        cout << "\n MSubMenu Atendimento " << endl;
        cout << "**********************************************************" << endl;
        cout << "1 - Chamar o proximo" << endl;
        cout << "2 - Finalizar atendimento" << endl;
        cout << "3 - Exibir pacientes em atendimento" << endl;
        cout << "4 - Voltar ao menu anterior" << endl;
        cout << "----------------------------------------------" << endl;
        cout << "\nDigite a opcao desejada: ";
        cin >> response;

        switch (response)
        {
        case 1:
        {
            if (priorityQueue->isEmpty())
            {
                messagesErrorsWarning("Nao ha pacientes aguardando atendimento.");
                break;
            }

            Patient pacienteChamado = priorityQueue->consultNext();
            pacienteChamado.setStagePatient(StageOfPatientCare::EM_ATENDIMENTO);

            if (priorityQueue->removePatientBegin())
            {
                queuePatientCareHistory->enqueue(pacienteChamado);

                medicalCare->callTheNextPatient(queuePatientCareHistory->getPatient()); // Referencia o original
                cout
                    << "\n---------------------------------------------------------\n";
                cout << "Paciente chamado: " << pacienteChamado.getName()
                     << " | ID: " << pacienteChamado.getId()
                     << " | Prioridade: " << pacienteChamado.showPriority()
                     << " | Tempo de espera: " << pacienteChamado.getTimeOfWaiting() << " min. \n";
                cout << "Status: " << pacienteChamado.getStagePatient() << "\n";
                cout << "---------------------------------------------------------\n\n";
            }
            else
            {
                cerr << "Erro eo tentar remover o paciente da fila de pioridades;" << endl;
            }

            break;
        }
        case 2:
        {
            int idPaciente;
            string prontuario;

            cout << "Digite o ID do paciente que concluiu o atendimento: ";
            cin >> idPaciente;
            cin.ignore();

            cout << "Digite o prontuario: ";
            getline(cin, prontuario);

            if (medicalCare->concludeHospitalEncounter(prontuario, idPaciente))
            {
                messagesSucess("Atendimento concluido com sucesso.");
            }
            else
            {
                messagesErrorsWarning("Paciente nao encontrado em atendimento.");
            }

            break;
        }
        case 3:
            medicalCare->showPatientsInCare();
            break;
        case 4:
            repeat = false;
            break;
        default:
            messagesErrorsWarning("Opcao invalida! Tente novamente.");
            continue;
        }
    } while (repeat);
}
// =======================================================
// MENU PATIENT
// =======================================================
void menuPatientReclassifyPriority(PriorityQueue &fila, int &proximoId)
{
    bool repeat = true;
    int option = -1;

    if (fila.isEmpty())
    {
        messagesErrorsWarning("Fila de prioridade vazia.");
        repeat = false;
    }

    while (repeat)
    {
        cout << "\n******************************************************************************************************" << endl;
        cout << "SubMenu ATUALIZAR A PRIORIDADE DO PACIENTE " << endl;
        cout << "******************************************************************************************************" << endl;
        cout << "Informe o ID do cliente ou digite 0 para voltar ao menu anterior >>> " << endl;

        cin >> option;

        if (option == 0)
        {
            repeat = false;
        }
        if (option > 0)
        {

            if (option > proximoId - 1)
            {
                messagesErrorsWarning("O id nao pode ser maior que os Ids dos pacientes cadastrados!");
                continue;
            }

            int prioridade = -1;

            while (true)
            {
                cout << "---------------------------------------------- " << endl;
                cout << "Lista de Prioridades " << endl;
                cout << "---------------------------------------------- " << endl;
                cout << "1 - Emergencia [Vermelho]" << endl;
                cout << "2 - Muito urgente [Laranja] " << endl;
                cout << "3 - Urgente [Amarelo]" << endl;
                cout << "4 - Pouco urgente [Verde] " << endl;
                cout << "5 - Nao urgente [Azul]" << endl;
                cout << "6 - Voltar ao menu principal" << endl;
                cout << "---------------------------------------------- " << endl;
                cout << "Informe a prioridade do paciente: ";
                cin >> prioridade;

                if (prioridade == 6)
                {
                    repeat = false;
                    break;
                }
                else if (prioridade > 0 && prioridade < 6)
                {
                    fila.priorityUpdatePatient(option, prioridade);
                    repeat = false;
                    break;
                }
                else
                {
                    messagesErrorsWarning("A prioridade deve esta entre 0 e 5. Ou 6 para sair.");
                }
            }
        }
    }
}

// paaciente registrar desistencia
void menuRegisterWithdrawal(PriorityQueue &fila, int &proximoId, LinkedListDropOutPatient &linkedListDropOutPatient)
{
    bool repeat = true;
    int option = -1;

    if (fila.isEmpty())
    {
        messagesErrorsWarning("Fila de prioridade vazia.");
        repeat = false;
    }

    while (repeat)
    {
        cout << "\n******************************************************************************************************" << endl;
        cout << "SUBMENU REGISTRAR DESISTENCIA DO PACIENTE " << endl;
        cout << "******************************************************************************************************" << endl;
        cout << "Informe o ID do cliente desistente ou digite 0 para voltar ao menu anterior >>> " << endl;

        cin >> option;

        if (option > proximoId - 1)
        {
            messagesErrorsWarning("O id nao pode ser maior que os Ids dos pacientes cadastrados!");
            continue;
        }else if (option == 0)
        {
            repeat = false;
        }
        else if (option > 0)
        {
            Patient patient = fila.RegisterWithdrawal(option);

            if (patient.getId()>0){
                linkedListDropOutPatient.insertLinkedListDropOutPatient(patient);
                messagesSucess("Paciente "+patient.getName()+" esta na lista de desistente.");
            }

        }
    }
}
// =======================================================
// CADASTROS PADRÕES
// =======================================================

// =======================================================
// CONFIGURaÇÕES
// =======================================================
void menuDividers()
{
    cout << "------------------------------------------------------------------" << endl;
    cout << endl;
}

void deleteTerminal()
{
    system("cls");
}

void messagesSucess(string messsage)
{
    cout << "\n---------------------------------------------------------\n";
    cout << messsage << "\n";
    cout << "---------------------------------------------------------\n\n";
}

void messagesErrorsWarning(string messsage)
{
    cout << "\n<>-_-<><>-_-<><>-_-<><>-_-<><>-_-<><>-_-<><>-_-<><>-_-<><>-_-<><>-_-<>\n";
    cout << messsage << "\n";
    cout << "<>-_-<><>-_-<><>-_-<><>-_-<><>-_-<><>-_-<><>-_-<><>-_-<><>-_-<><>-_-<>\n\n";
}
