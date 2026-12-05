#include "../models/MedicalCare.hpp"

// implementação da classe MedicalCare
MedicalCare::MedicalCare()
{
    // inicialmente vazio, Mas pode vim uma referencia da fila de prioridade, e do historico do paciente
    // pois é essa classe que vai remover o proximo da fila de prioridade
    // e que vai gerar o historico de atendimento do cliente
}

void MedicalCare::callTheNextPatient(Patient *patient)
{
    this->listOfPatientsEncounters.push_back(patient);
}

bool MedicalCare::concludeHospitalEncounter(string medicalReport, int patientId)
{
    Patient *patientFound = nullptr;

    for (Patient *patient : listOfPatientsEncounters){
        if (patient->getId() == patientId)
        {
            patientFound = patient;
            break;
        }
    }

    if (patientFound == nullptr){
        return false;
    }

    patientFound->setMedicalRecord(medicalReport);
    listOfPatientsEncounters.remove(patientFound);

    return true;
}

void MedicalCare::showPatientsInCare()
{
    if (listOfPatientsEncounters.empty())
    {
        cout << "Nenhum paciente em atendimento." << endl;
        return;
    }

    cout << " ID  |  NOME  |  IDADE  |  QUEIXA  |  PRIORIDADE  |  CHEGADA  |  RECLASSIFICACAO  | ATENDIMENTO  |  PRONTUARIO  |  ESTAGIO" << endl;
    cout << "----------------------------------------------------------------------------------------------------------------------------" << endl;

    for (Patient *patient : listOfPatientsEncounters)
    {
        patient->showPatient();
    }
}

MedicalCare::~MedicalCare()
{
    if (this->listOfPatientsEncounters.size() > 0)
    {
        this->listOfPatientsEncounters.clear();
    }
}
