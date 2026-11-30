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

int MedicalCare::indexPatientInList(int idPatient)
{
}
bool MedicalCare::concludeHospitalEncounter(string medicalReport, Patient *patient)
{
    // atribuir ao paciente tal, os medicamentos
    patient->setMedicalRecord(medicalReport);

    for (Patient *patient : this->listOfPatientsEncounters)
    {

        if (patient->getId() == patient->getId())
        {
            this->listOfPatientsEncounters.remove(patient);
            // erase -> remove pelo indice
            //  this->listOfPatientsEncounters.erase(indice);
            return true;
        }
    }
}

MedicalCare::~MedicalCare()
{
    if (this->listOfPatientsEncounters.size() > 0)
    {
        this->listOfPatientsEncounters.clear();
    }
}
