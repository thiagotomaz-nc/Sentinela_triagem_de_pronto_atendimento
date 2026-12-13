#include "models/EmergencyCareUnit.hpp"
#include "models/Shifts.hpp"
#include "models/MedicalCare.hpp"
#include "models/patient.hpp"
#include "models/PriorityQueue.hpp"
#include "models/QueuePatientCareHistory.hpp"
#include "models/LinkedListDropOutPatient.hpp"
#include "enuns/enumTypeActions.h"

#include <iostream>
#include <iomanip>
#include <utility>
#include <vector>
#include "enuns/enumPriorityTimeColor.h"

using namespace std;

// menus
void menuShift(EmergencyCareUnit *healthUnit, int &proximoId, PriorityQueue &priorityQueue, LinkedListDropOutPatient &dropouts, QueuePatientCareHistory &careHistory); // recebe os dados necessários para gerar o relatório ao encerrar o plantão
void menuMedicalCare(EmergencyCareUnit *healthUnit, PriorityQueue *priorityQueue, MedicalCare *medicalCare, QueuePatientCareHistory *queuePatientCareHistory);
void menuPatientReclassifyPriority(PriorityQueue &filam, int &proximoId, vector<pair<Patient, TypeActions>> &actions);
void menuRegisterWithdrawal(PriorityQueue &fila, int &proximoId, LinkedListDropOutPatient &linkedListDropOutPatient, vector<pair<Patient, TypeActions>> &actions);
void undoLastAction(PriorityQueue &fila, LinkedListDropOutPatient &dropouts, vector<pair<Patient, TypeActions>> &actions);

// FUNCOES
void shiftRegister(EmergencyCareUnit *healthUnit, int horarioInicio, int horarioFinal, string nameShift);
void shiftAdvancedClock(EmergencyCareUnit *healthUnit, PriorityQueue &priorityQueue, int &proximoId, LinkedListDropOutPatient &dropouts, QueuePatientCareHistory &careHistory); // gera o relatório quando o relógio alcança o fim do plantão
void showDailyReport(EmergencyCareUnit *healthUnit, int totalRegistered, PriorityQueue &priorityQueue, LinkedListDropOutPatient &dropouts, QueuePatientCareHistory &careHistory);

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
    MedicalCare medicalCare; // classe de atendimento
    LinkedListDropOutPatient linkedListDropOutPatient; // lista de desistentes
    QueuePatientCareHistory queuePatientCareHistory; // fila de historico de atendimentos do cliente
    vector<pair<Patient, TypeActions>> actions; // vector de par de valores <Pacientes, tipos de actions>;
    int proximoId = 1; // atualizar conforme os cadastros

    cout
        << endl;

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
            menuShift(&healthUnit, proximoId, fila, linkedListDropOutPatient, queuePatientCareHistory); // passa os dados atuais para o relatório automático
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

                if (paciente.getPriority() == 0)
                {
                    paciente.setStagePatient(StageOfPatientCare::EM_ATENDIMENTO);
                    paciente.setTimeMedicalCare(healthUnit.getShiftLast().getShiftClock());
                    paciente.setTimeOfWaiting(healthUnit.getShiftLast().getShiftClock() - paciente.getArrival());

                    queuePatientCareHistory.enqueue(paciente);

                    medicalCare.callTheNextPatient(queuePatientCareHistory.getPatient()); // Referencia o original
                    messagesSucess("Pacinente " + paciente.getName() + " com prioridade [ " + paciente.showPriority() + " ] cadastrado na lista de atendimento.");
                }
                else
                {
                    if (fila.RegisterArrival(paciente))
                    {
                        actions.push_back(make_pair(paciente, TypeActions::CHEGADA));
                        messagesSucess("Paciente " + paciente.getName() + " com prioridade [ " + paciente.showPriority() + " ] cadastrado com sucesso. Aguarde atendimento...");
                        fila.ListWaitingQueue();
                    }
                }
            }
            else
            {
                messagesErrorsWarning("Nao ha plantao ativo. Ative um Plantao para continuar o cadastro de paciente!");
                continue;
            }

            break;
        }
        case 3:
            menuPatientReclassifyPriority(fila, proximoId, actions);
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
            menuRegisterWithdrawal(fila, proximoId, linkedListDropOutPatient, actions);
            break;
        case 7:
            undoLastAction(fila, linkedListDropOutPatient, actions);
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
                shiftAdvancedClock(&healthUnit, fila, proximoId, linkedListDropOutPatient, queuePatientCareHistory); // fecha automaticamente ao atingir o horário previsto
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
void menuShift(EmergencyCareUnit *healthUnit, int &proximoId, PriorityQueue &priorityQueue, LinkedListDropOutPatient &dropouts, QueuePatientCareHistory &careHistory)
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
            if (healthUnit->isEmpty() || !healthUnit->getShiftLast().getShiftStatus()) // valida antes de acessar o último plantão
            {
                messagesErrorsWarning("Nao ha plantao em andamento para finalizar.");
                break;
            }

            healthUnit->getShiftLast().shiftClose();
            messagesSucess("Plantao (" + healthUnit->getShiftLast().getShiftName() + ") finalizado com sucesso.");
            showDailyReport(healthUnit, proximoId - 1, priorityQueue, dropouts, careHistory); // exibe automaticamente após o término
            break;
        case 3:
            deleteTerminal();
            repeat = false;
            break;

        default:
            break;
        }

    } while (repeat);
}

void shiftAdvancedClock(EmergencyCareUnit *healthUnit, PriorityQueue &priorityQueue, int &proximoId, LinkedListDropOutPatient &dropouts, QueuePatientCareHistory &careHistory)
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
            if (healthUnit->getShiftLast().getShiftClock() >= healthUnit->getShiftLast().getShiftEndTime()) // término automático ao alcançar 360 minutos
            {
                healthUnit->getShiftLast().shiftClose();
                messagesSucess("Plantao (" + healthUnit->getShiftLast().getShiftName() + ") finalizado ao atingir o tempo previsto.");
                showDailyReport(healthUnit, proximoId - 1, priorityQueue, dropouts, careHistory); // exibe o relatório somente após o término
            }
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
            pacienteChamado.setTimeMedicalCare(healthUnit->getShiftLast().getShiftClock());
            pacienteChamado.setTimeOfWaiting(healthUnit->getShiftLast().getShiftClock() - pacienteChamado.getArrival());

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

void showDailyReport(EmergencyCareUnit *healthUnit, int totalRegistered, PriorityQueue &priorityQueue, LinkedListDropOutPatient &dropouts, QueuePatientCareHistory &careHistory)
{
    vector<Patient> calledPatients = careHistory.getPatientsInCallOrder();
    int totalWaitByPriority[5] = {};
    int patientsByPriority[5] = {};
    int outsideRecommendedTime = 0;
    int maximumWait = -1;
    Patient longestWaitingPatient;

    for (Patient &patient : calledPatients)
    {
        int priorityIndex = -1;
        switch (patient.getPriority())
        {
        case static_cast<int>(PriorityTimeColor::VERMELHO):
            priorityIndex = 0;
            break;
        case static_cast<int>(PriorityTimeColor::LARANJA):
            priorityIndex = 1;
            break;
        case static_cast<int>(PriorityTimeColor::AMARELO):
            priorityIndex = 2;
            break;
        case static_cast<int>(PriorityTimeColor::VERDE):
            priorityIndex = 3;
            break;
        case static_cast<int>(PriorityTimeColor::AZUL):
            priorityIndex = 4;
            break;
        }

        if (priorityIndex >= 0)
        {
            totalWaitByPriority[priorityIndex] += patient.getTimeOfWaiting();
            patientsByPriority[priorityIndex]++;
            if (patient.getTimeOfWaiting() > patient.getPriority())
            {
                outsideRecommendedTime++;
            }
        }

        if (patient.getTimeOfWaiting() > maximumWait)
        {
            maximumWait = patient.getTimeOfWaiting();
            longestWaitingPatient = patient;
        }
    }

    cout << "\n**********************************************************" << endl;
    cout << "RELATORIO DO DIA"; // identifica o relatório como exclusivo do plantão encerrado
    if (!healthUnit->isEmpty())
    {
        cout << " | " << healthUnit->getShiftLast().getShiftDateBR()
             << " | " << healthUnit->getShiftLast().getShiftName()
             << " | Relogio: " << healthUnit->getShiftLast().getShiftClock() << " min.";
    }
    cout << "\n**********************************************************" << endl;
    cout << "Total de pacientes registrados: " << totalRegistered << endl;
    cout << "Pacientes atendidos/chamados: " << calledPatients.size() << endl;
    cout << "Pacientes desistentes: " << dropouts.getSize() << endl;
    cout << "Pacientes aguardando: " << priorityQueue.getSize() << endl;
    cout << "\nTempo medio de espera por classe de risco (atendidos):" << endl;

    const string priorityNames[5] = {"Vermelho - Emergencia", "Laranja - Muito urgente", "Amarelo - Urgente", "Verde - Pouco urgente", "Azul - Nao urgente"};
    for (int i = 0; i < 5; i++)
    {
        cout << "  " << priorityNames[i] << ": ";
        if (patientsByPriority[i] == 0)
        {
            cout << "sem pacientes atendidos" << endl;
        }
        else
        {
            cout << fixed << setprecision(1) << static_cast<double>(totalWaitByPriority[i]) / patientsByPriority[i] << " min." << endl;
        }
    }
    cout << defaultfloat;

    if (maximumWait < 0)
    {
        cout << "\nMaior tempo de espera registrado: sem atendimentos" << endl;
    }
    else
    {
        cout << "\nMaior tempo de espera registrado: " << maximumWait << " min. | Paciente: "
             << longestWaitingPatient.getName() << " | ID: " << longestWaitingPatient.getId() << endl;
    }
    cout << "Pacientes atendidos fora do tempo maximo recomendado: " << outsideRecommendedTime << endl;
    cout << "\nPacientes atendidos, na ordem em que foram chamados:" << endl;
    if (calledPatients.empty())
    {
        cout << "  Nenhum paciente chamado." << endl;
    }
    else
    {
        cout << "  # | ID | Nome | Classe de risco | Espera ate chamada | Horario da chamada" << endl;
        for (size_t i = 0; i < calledPatients.size(); i++)
        {
            Patient &patient = calledPatients[i];
            cout << "  " << (i + 1) << " | " << patient.getId() << " | " << patient.getName()
                 << " | " << patient.showPriority() << " | " << patient.getTimeOfWaiting()
                 << " min. | " << patient.getTimeMedicalCare() << " min." << endl;
        }
    }
    cout << "**********************************************************" << endl;
}

// =======================================================
// MENU PATIENT
// =======================================================
void menuPatientReclassifyPriority(PriorityQueue &fila, int &proximoId, vector<pair<Patient, TypeActions>> &actions)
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
                    Patient patient = fila.findPatientById(option);
                    if (patient.getId() < 1)
                    {
                        messagesErrorsWarning("Paciente nao encontrado na fila de prioridade.");
                        repeat = false;
                        break;
                    }

                    if (fila.priorityUpdatePatient(option, prioridade) &&
                        patient.getPriority() != prioridade)
                    {
                        actions.push_back(make_pair(patient, TypeActions::RECLASSIFICACAO));
                    }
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
void menuRegisterWithdrawal(PriorityQueue &fila, int &proximoId, LinkedListDropOutPatient &linkedListDropOutPatient, vector<pair<Patient, TypeActions>> &actions)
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
        }
        else if (option == 0)
        {
            repeat = false;
        }
        else if (option > 0)
        {
            Patient patient = fila.RegisterWithdrawal(option);

            if (patient.getId() > 0)
            {
                patient.setStagePatient(StageOfPatientCare::DESISTENCIA);
                linkedListDropOutPatient.insertLinkedListDropOutPatient(patient);
                actions.push_back(make_pair(patient, TypeActions::DESISTENCIA));
                messagesSucess("Paciente " + patient.getName() + " esta na lista de desistente.");
            }
        }
    }
}

void undoLastAction(PriorityQueue &fila, LinkedListDropOutPatient &dropouts, vector<pair<Patient, TypeActions>> &actions)
{
    if (actions.empty())
    {
        messagesErrorsWarning("Nao ha acao para desfazer.");
        return;
    }

    pair<Patient, TypeActions> action = actions.back();
    if (action.second == TypeActions::CHEGADA)
    {
        Patient patient = fila.RegisterWithdrawal(action.first.getId());
        if (patient.getId() > 0)
        {
            actions.pop_back();
            messagesSucess("Cadastro do paciente " + patient.getName() + " desfeito.");
            return;
        }
        messagesErrorsWarning("Nao foi possivel desfazer o cadastro.");
        return;
    }

    if (action.second == TypeActions::DESISTENCIA)
    {
        if (!dropouts.removeLinkedListDropOutPatient(action.first.getId()))
        {
            messagesErrorsWarning("Nao foi possivel desfazer a desistencia.");
            return;
        }

        Patient patient = action.first;
        actions.pop_back();
        patient.setStagePatient(StageOfPatientCare::FILA_PRIORIDADE);
        fila.RegisterArrival(patient);
        messagesSucess("Desistencia do paciente " + patient.getName() + " desfeita.");
        return;
    }

    int previousPriority;
    switch (action.first.getPriority())
    {
    case static_cast<int>(PriorityTimeColor::VERMELHO):
        previousPriority = 1;
        break;
    case static_cast<int>(PriorityTimeColor::LARANJA):
        previousPriority = 2;
        break;
    case static_cast<int>(PriorityTimeColor::AMARELO):
        previousPriority = 3;
        break;
    case static_cast<int>(PriorityTimeColor::VERDE):
        previousPriority = 4;
        break;
    case static_cast<int>(PriorityTimeColor::AZUL):
        previousPriority = 5;
        break;
    default:
        messagesErrorsWarning("Prioridade anterior invalida.");
        return;
    }

    if (fila.priorityUpdatePatient(action.first.getId(), previousPriority))
    {
        actions.pop_back();
        messagesSucess("Prioridade do paciente " + action.first.getName() + " restaurada.");
    }
    else
    {
        messagesErrorsWarning("Nao foi possivel desfazer a reclassificacao.");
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
