#include "models/EmergencyCareUnit.hpp"
#include "models/Shifts.hpp"
#include "models/MedicalCare.hpp"
#include "models/patient.hpp"
#include "models/PriorityQueue.hpp"
#include "models/QueuePatientCareHistory.hpp"
#include "models/LinkedListDropOutPatient.hpp"

#include <iostream>
#include <vector>
#include "enuns/enumPriorityColorTime.h"

using namespace std;

// menus
void menuShift(Shift *shift);
void menuMedicalCare(Shift *shift, PriorityQueue *priorityQueue, MedicalCare *medicalCare, QueuePatientCareHistory *queuePatientCareHistory);

// FUNCOES
void patientRegistrationMenu(PriorityQueue &fila, Shift &shift, int &proximoId);
void shiftRegister(Shift *shift, int horarioInicio, int horarioFinal, string nameShift);
void shiftAdvancedClock(Shift *shift);

// configurações
void deleteTerminal();
void menuDividers();
void messagesSucess(string messsage);
void messagesErrorsWarning(string messsage);

int main()
{
    bool repeat = true;
    int response = 0;
    EmergencyCareUnit healthUnit;
    Shift shift;
    PriorityQueue fila;
    MedicalCare medicalCare;
    QueuePatientCareHistory queuePatientCareHistory;
    int proximoId = 1; // atualizar conforme os cadastros

    cout
        << endl;

    // criar um order, através dos produtos, podendo inclusive cadastrar novos produtos, editar, excluir (desativas), consultar
    do
    {
        cout << "\n MENU DE TRIAGEM " << healthUnit.getNameEmergencyCareUnit() << endl;
        cout << "**********************************************************" << endl;
        cout << "1 - Plantao" << endl;
        cout << "2 - Cadastrar Paciente" << endl;
        cout << "3 - Atualizar prioridade do Paciente" << endl;
        cout << "4 - Fila de Espera" << endl;
        cout << "5 - Atendimento" << endl;
        cout << "6 - Avancar o Relogio" << endl;
        cout << "7 - Sair do sistema" << endl;
        cout << "----------------------------------------------" << endl;
        cout << "\nDigite a opcao desejada: ";
        cin >> response;

        deleteTerminal();

        switch (response)
        {
        case 1:
            menuShift(&shift);
            break;
        case 2:
            {
                if (!shift.getShiftStatus()) // obrigatorio cadastrar um plantao para cadastrar paciente
                {
                    messagesErrorsWarning("Nao ha plantao em andamento. Cadastre um Plantao abaixo antes de iniciar");
                    continue;
                }

                cout << "**********************************************************" << endl;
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
                    prioridade,
                    shift.getShiftClock(), // para a chegada, no momento (implementar depois)
                    StageOfPatientCare::FILA_PRIORIDADE);

                fila.RegisterArrival(paciente);

                messagesSucess("Pacinente " + paciente.getName() + " com prioridade [ " + paciente.showPriority() + " ] cadastrado com sucesso. Aguarde atendimento...");

                // shift.AdvanceClock(1);
                fila.ListWaitingQueue();
                break;
            }
        case 3:
            fila.ListWaitingQueue();
            break;
        case 4:
            menuMedicalCare(&shift, &fila, &medicalCare, &queuePatientCareHistory);
            break;
        case 5:
            menuMedicalCare(&shift, &fila, &medicalCare, &queuePatientCareHistory);
            break;
        case 6:{
            deleteTerminal();
            if (shift.getShiftStatus())
            {
                shiftAdvancedClock(&shift);
            }else{
                messagesErrorsWarning("Nenhum plantao iniciado, por favor inicie um plantao, opcao 1.");
            }

            break;
        }
        case 7:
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
void menuShift(Shift *shift)
{
    bool response = true;
    int option = -1;

    do
    {
        cout << "\n SubMenu Plantao " << endl;
        cout << "-------------------------------------------------" << endl;
        cout << "1 - Iniciar Plantao Padrao (0 a 360 minutos)" << endl;
        cout << "2 - Finalizar ultimo Plantao" << endl;
        cout << "3 - Voltar ao menu anterior" << endl;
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
            if (shift->getShiftStatus())
            {
                messagesErrorsWarning("Plantao (" + shift->getShiftName() + ") em andamento. Inicio plantao: [ " + to_string(shift->getShiftStartTime()) + " ] minutos - fim previsto: [ " + to_string(shift->getShiftEndTime()) + " ] minutos\nImpossivel iniciar outro plantao antes de encerrar o anterior.");
                break;
            }

            // horarios de padrao
            int horarioInicio = 0;
            int horarioFim = 360;

            string nomePlantao;

            cout << "Nome do plantao: ";
            getline(cin >> ws, nomePlantao);

            if (nomePlantao.empty())
            {
                messagesErrorsWarning("O nome do plantao nao pode ficar vazio.");
                break;
            }

            shiftRegister(shift, horarioInicio, horarioFim, nomePlantao);

            break;
        }

        case 2:
            deleteTerminal();
            if (!shift->getShiftStatus())
            {
                messagesErrorsWarning("Nao ha plantao em andamento para finalizar.");
                break;
            }

            shift->shiftClose();
            messagesSucess("Plantao (" + shift->getShiftName() + ") finalizado.");
            break;
        case 3:
            deleteTerminal();
            response = false;
            break;

        default:
            break;
        }

    } while (response);
}

void shiftAdvancedClock(Shift *shift)
{
    bool response = true;
    int option = -1;


    do
    {
        cout << "\n SubMenu Avancar relogio " << endl;
        cout << "******************************************************************************************************" << endl;
        cout << "1 - Digite o total de minutos que deseja avancar o relogio ou digite zero para voltar ao menu anterior " << endl;
        cout << "----------------------------------------------" << endl;
        cout << "\nDigite a opcao desejada: ";
        cin >> option;

        if (option > 0)
        {
            deleteTerminal();
            shift->AdvanceClock(option);
            messagesSucess("Hora atual [ " + to_string(shift->getShiftClock()) + " ] minutos. Adicionado ( +" + to_string(option) + " ) minutos. ");
            response = false;
        }
        else if (option < 0)
        {
            deleteTerminal();
            messagesErrorsWarning("Por favor, digite um valor a partir de 1 minuto. Tente novamente!");
            continue;
        }
        else
        {
            response = false;
            deleteTerminal();
        }

    } while (response);
}

void shiftRegister(Shift *shift, int horarioInicio, int horarioFim, string nameShift)
{

    // sobrescreve os horarios
    shift->setShiftStartTime(horarioInicio);
    shift->setShiftEndTime(horarioFim);

    shift->setShiftName(nameShift);
    shift->shiftToStart();

    deleteTerminal();

    messagesSucess(
        "Plantao (" + shift->getShiftName() + ") iniciado com sucesso em " + shift->getShiftDateBR() +
        ". Inicio: " + to_string(shift->getShiftStartTime()) +
        " minutos; fim: " + to_string(shift->getShiftEndTime()) + " minutos.");
}

// =======================================================
// MENU ATENDIMENTOS
// =======================================================
void menuMedicalCare(Shift *shift, PriorityQueue *priorityQueue, MedicalCare *medicalCare, QueuePatientCareHistory *queuePatientCareHistory)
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

        deleteTerminal();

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
                     << " | Prioridade: " << pacienteChamado.showPriority() << "\n";
                cout << "Status: Em atendimento\n";
                cout << "---------------------------------------------------------\n\n";
            }
            else
            {
                cerr << "Erro eo tentar remover o paciente da fila de pioridades;" << endl;
            }

            break;
        }
        case 2:
            break;
        case 3:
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
// MENU CADASTRAR patient
// =======================================================
void patientRegistrationMenu(PriorityQueue &fila, Shift &shift, int &proximoId)
{

    int responseMenuOrder = 0;
    bool repeat = true;

    menuDividers();
    do
    {
        cout << "SubMenu - Cadastrar paciente" << endl;
        cout << "**********************************************************" << endl;
        cout << "1 - Cadastrar paciente" << endl;
        cout << "2 - Voltar ao menu principal" << endl;
        cout << "---------------------------------------------------------" << endl;
        cout << "\nDigite a opcao desejada: ";
        cin >> responseMenuOrder;
        cout << "---------------------------------------------------------" << endl;

        deleteTerminal();

        switch (responseMenuOrder)
        {
        case 1:
        {
            if (!shift.getShiftStatus()) // obrigatorio cadastrar um plantao para cadastrar paciente
            {
                messagesErrorsWarning("Nao ha plantao em andamento. Cadastre um Plantao abaixo antes de iniciar");
                continue;
            }

            cout << "**********************************************************" << endl;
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
                prioridade,
                shift.getShiftClock(), // para a chegada, no momento (implementar depois)
                StageOfPatientCare::FILA_PRIORIDADE);

            fila.RegisterArrival(paciente);

            messagesSucess("Pacinente " + paciente.getName() + " com prioridade [ " + paciente.showPriority() + " ] cadastrado com sucesso. Aguarde atendimento...");

            // shift.AdvanceClock(1);
            fila.ListWaitingQueue();
            break;
        }
        case 2:
            repeat = false;
            break;
        default:
            messagesErrorsWarning("Opção invalida, tente novamente!");
            break;
        }
    } while (repeat);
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
