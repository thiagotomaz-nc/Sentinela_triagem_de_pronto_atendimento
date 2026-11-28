#include "models/EmergencyCareUnit.hpp"
#include "models/Shifts.hpp"
#include "models/MedicalCare.hpp"
#include "models/patient.hpp"
#include "models/PriorityQueue.hpp"

#include <iostream>
#include <vector>
#include "enuns/enumPriorityColorTime.h"

using namespace std;
// menus
void menuShift(Shift *shift);

// FUNCOES
void patientRegistrationMenu(PriorityQueue &fila, Shift &shift, int &proximoId);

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
    int proximoId = 1; // atualizar conforme os cadastros

    cout
        << endl;

    // criar um order, através dos produtos, podendo inclusive cadastrar novos produtos, editar, excluir (desativas), consultar
    do
    {
        cout << "\n MENU DE TRIAGEM " << healthUnit.getNameEmergencyCareUnit() << endl;
        cout << "**********************************************************" << endl;
        cout << "1 - Plantao" << endl;
        cout << "2 - Triagem Pacientes" << endl;
        cout << "3 - Fila de Espera" << endl;
        cout << "4 - Atendimento" << endl;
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
            break;
        case 3:
            patientRegistrationMenu(fila, shift, proximoId);
            break;
        case 4:
            break;
        case 5:
            break;
        case 6:
            break;
        case 7:
            break;
        case 8:
            break;
        case 9:
            fila.showPatientsPriority();
            break;
        case 10:
            break;
        case 11:
            break;
        case 12:
            break;
        case 13:
            /* code */
            repeat = false;
            break;

        default:
            messagesErrorsWarning("Opcao invalida! Tente novamente.");
            continue;
        }
    } while (repeat);

    return 0;
}

void menuShift(Shift *shift)
{
    bool response = true;
    int option = -1;

    do
    {
        cout << "\n SubMenu Plantao " << endl;
        cout << "-------------------------------------------------" << endl;
        cout << "1 - Iniciar Plantao" << endl;
        cout << "2 - Finalizar ultimo Plantao" << endl;
        cout << "3 - Voltar ao menu anterior" << endl;
        cout << "----------------------------------------------" << endl;
        cout << "\nDigite a opcao desejada: ";
        cin >> option;

        deleteTerminal();

        switch (option)
        {
        case 1:
        {
            if (shift->getShiftStatus())
            {
                messagesErrorsWarning("Plantao (" + shift->getShiftName() + ") em andamento. Impossivel iniciar outro.");
                break;
            }

            int opcaoInicio = 0;
            cout << "\n SubMenu Modos de Plantao " << endl;
            cout << "----------------------------------------------" << endl;
            cout << "1 - Padrao (0 a 360 minutos)" << endl;
            cout << "2 - Personalizado" << endl;
            cout << "3 - Voltar" << endl;
            cout << "----------------------------------------------" << endl;
            cout << "\nDigite a opcao desejada: ";
            cin >> opcaoInicio;
            deleteTerminal();

            if (opcaoInicio == 3)
            {
                break;
            }

            if (opcaoInicio != 1 && opcaoInicio != 2)
            {
                messagesErrorsWarning("Opcao invalida.");
                break;
            }
            //horarios de padrao
            int horarioInicio = 0;
            int horarioFim = 360;

            cout << "**********************************************************" << endl;
            cout << "Menu - Dados do plantao" << endl;
            cout << "**********************************************************" << endl;
            string nomePlantao;

            cout << "Nome do plantao: ";
            getline(cin >> ws, nomePlantao);

            if (nomePlantao.empty())
            {
                messagesErrorsWarning("O nome do plantao nao pode ficar vazio.");
                break;
            }

            if (opcaoInicio == 2) //se for personalizado
            {
                cout << "Horario de inicio (em minutos): ";
                cin >> horarioInicio;

                cout << "Horario de fim (em minutos): ";
                cin >> horarioFim;

                if (horarioInicio < 0 || horarioFim <= horarioInicio) //verifica horarios validos
                {
                    messagesErrorsWarning("Horarios invalidos. Informe minutos nao negativos e um fim posterior ao inicio.");
                    break;
                }
                //sobrescreve os horarios
                shift->setShiftStartTime(horarioInicio);
                shift->setShiftEndTime(horarioFim);
            }
            else //se for padrao
            {
                shift->setShiftStartTime(horarioInicio);
                shift->setShiftEndTime(horarioFim);
            }

            shift->setShiftName(nomePlantao);
            shift->shiftToStart();
            messagesSucess(
                "Plantao (" + shift->getShiftName() + ") iniciado com sucesso em " + shift->getShiftDateBR() +
                ". Inicio: " + to_string(shift->getShiftStartTime()) +
                " minutos; fim: " + to_string(shift->getShiftEndTime()) + " minutos.");
            break;
        }
        case 2:
            if (!shift->getShiftStatus())
            {
                messagesErrorsWarning("Nao ha plantao em andamento para finalizar.");
                break;
            }

            shift->shiftClose();
            messagesSucess("Plantao (" + shift->getShiftName() + ") finalizado.");
            break;
        case 3:
            response = false;
            break;

        default:
            break;
        }

    } while (response);
}

// =======================================================
// MENU CADASTRAR patient
// =======================================================
// Menu de gerenciamento dos pedidos
void patientRegistrationMenu(PriorityQueue &fila, Shift &shift, int &proximoId)
{

    int responseMenuOrder = 0;
    bool repeat = true;

    menuDividers();
    do
    {
        cout << "Menu - Cadastrar paciente" << endl;
        cout << "**********************************************************" << endl;
        cout << "1 - Cadastrar paciente" << endl;
        cout << "2 - " << endl;
        cout << "3 - " << endl;
        cout << "4 - " << endl;
        cout << "5 - " << endl;
        cout << "6 - " << endl;
        cout << "7 - " << endl;
        cout << "8 - Voltar ao menu principal" << endl;
        cout << "---------------------------------------------------------" << endl;
        cout << "\nDigite a opcao desejada: ";
        cin >> responseMenuOrder;
        cout << "---------------------------------------------------------" << endl;

        deleteTerminal();

        switch (responseMenuOrder)
        {
        case 1:
        {
            if (!shift.getShiftStatus()) //obrigatorio cadastrar um plantao para cadastrar paciente
            {
                messagesErrorsWarning("Nao ha plantao em andamento.");
                cout << "Cadastre um Plantao abaixo antes de iniciar:" << endl;
                menuShift(&shift);
            }

            cout << "**********************************************************" << endl;
            cout << "Menu - Dados do paciente" << endl;
            cout << "**********************************************************" << endl;
            string nome;
            string queixa;
            int idade;

            cout << "Nome: ";
            getline(cin >> ws, nome);

            cout << "Idade: ";
            cin >> idade;

            if (idade <= 0)
            {
                messagesErrorsWarning("Idade invalida.");
                break;
            }

            cout << "Queixa: ";
            getline(cin >> ws, queixa); // para palavras com espaço, exemplo: dor de cabeça

            Patient paciente(
                nome,
                idade,
                queixa,
                5, // para sem classificação, no momento (implementar depois)
                0, // para a chegada, no momento (implementar depois)
                StageOfPatientCare::FILA_PRIORIDADE);

            paciente.setId(proximoId);

            fila.RegisterArrival(paciente);

            messagesSucess("Pacinente " + paciente.getName() + " com prioridade " + paciente.showPriority() + " cadastrado com sucesso. Aguarde atendimento...");

            proximoId++;

            fila.showPatientsPriority();
            break;
        }
        case 2:
            break;
        case 3:
            break;
        case 4:
            break;
        case 5:

            break;
        case 6:
            menuDividers();
            break;
        case 7:
            break;
        case 8:
            repeat = false;
            break;
        default:
            messagesErrorsWarning("Opção invalida, tente novamente!");
            break;
        }
    } while (repeat);
}

// =======================================================
// CONFIGURÇÕES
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
