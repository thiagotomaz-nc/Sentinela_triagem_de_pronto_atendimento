#include "../models/Patient.hpp"

// implementação da classe patient
// construtor vazio{}
Patient::Patient() {}

// Patient(const string &name, int age, const string &complaint, int priority, int arrival, StageOfPatientCare statusPatient){} // construtor parametrizado
Patient::Patient(int id, const string &name, int age, const string &complaint, int priority, int arrival, StageOfPatientCare statusPatient)
{
    this->id = id;
    this->name = name;
    this->age = age;
    this->complaint = complaint;
    this->priority = priority;
    this->arrival = arrival;
    this->stagePatient = statusPatient;
}

int Patient::getId() const
{
    return this->id;
}

void Patient::setId(int newId)
{
    this->id = newId;
}

string Patient::getName() const
{
    return this->name;
}
void Patient::setName(string newName)
{
    this->name = newName;
}

int Patient::getAge() const
{
    return this->age;
}
void Patient::setAge(int newAge)
{
    this->age = newAge;
}

string Patient::getComplaint() const
{
    return this->complaint;
}
void Patient::setComplaint(string newComplaint)
{
    this->complaint = newComplaint;
}

string Patient::getMedicalRecord() const
{
    return this->medicalRecord;
}

void Patient::setMedicalRecord(string newMedicalRecord) // string tambem, eu acho
{
    this->medicalRecord = newMedicalRecord;
}

int Patient::getPriority() const
{
    return this->priority;
}
string Patient::showPriority()
{
    switch (this->priority)
    {
    case 1:
        return "Emergencia";
    case 2:
        return "Muito Urgente";
    case 3:
        return "Urgente";
    case 4:
        return "Pouco urgente";
    default:
        return "Nao urgente";
    }
}

void Patient::setPriority(int newPriority)
{
    this->priority = newPriority;
}

int Patient::getArrival() const
{
    return this->arrival;
}
void Patient::setArrival(int newArrival)
{
    this->arrival = newArrival;
}

string Patient::getStagePatient()
{
    switch (this->stagePatient)
    {
    case StageOfPatientCare::FILA_PRIORIDADE:
        return "Paciente em Fila de Prioridade";
    case StageOfPatientCare::DESISTENCIA:
        return "Paciente desistente";
    case StageOfPatientCare::EM_ATENDIMENTO:
        return "Paciente em atendimento";
    default:
        return "Paciente perdido";
    }
}

void Patient::setStagePatient(StageOfPatientCare newStagePatient)
{
    this->stagePatient = newStagePatient;
}

void Patient::showPatient()
{
    cout << "-------------------------------------------------------------" << endl;
    cout << this->id << " | " << this->name << " | " << this->age << " | "
         << this->complaint << " | " << ((this->priority == -1) ? "Prioridade: sem classificacao" : showPriority())
         << " | " << this->arrival << " | " << ((this->medicalRecord.empty()) ? "Sem prontuario" : this->medicalRecord) << " | "
         << getStagePatient() << endl;
    cout << "-------------------------------------------------------------"
         << endl;
}

Patient::~Patient() {}
