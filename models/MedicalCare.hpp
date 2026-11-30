#ifndef _MEDICAL_CARE_
#define _MEDICAL_CARE_

#include <string>
#include <list>
#include "patient.hpp"
#include <iostream>

using namespace std;

class MedicalCare
{
private:
    list<Patient *> listOfPatientsEncounters;

public:
    MedicalCare();

    void callTheNextPatient(Patient *patient); //adiciona o paciente na lista de atendimento
    bool concludeHospitalEncounter(string medicalReport, Patient *patient); // remove da lista de atendimento
    int indexPatientInList(int idPatient); // procurar o indice do paciente e retornar-lo

    ~MedicalCare();
};

#endif
