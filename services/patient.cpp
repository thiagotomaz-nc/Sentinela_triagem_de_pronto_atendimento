#include "../models/Patient.hpp"

// implementação da classe patient
// construtor vazio{}
Patient::Patient() { this->id = -1; }

// Patient(const string &name, int age, const string &complaint, int priority, int arrival, StageOfPatientCare statusPatient){} // construtor parametrizado
Patient::Patient(int id, const string &name, int age, const string &complaint, int arrival, StageOfPatientCare statusPatient)
{
    this->id = id;
    this->name = name;
    this->age = age;
    this->complaint = complaint;
    this->arrival = arrival;
    this->stagePatient = statusPatient;
    this->timeReclassification = arrival;
    this->medicalRecord = "";
    this->timeMedicalCare = 0;
    this->timeOfWaiting=0;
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

void Patient::setTimeReclassification(int newTimeReclassification)
{
    this->timeReclassification = newTimeReclassification;
}

int Patient::getTimeReclassification()
{
    return this->timeReclassification;
}

void Patient::setTimeOfWaiting(int newTimeOfWaiting)
{
    this->timeOfWaiting = newTimeOfWaiting;
}

int Patient::getTimeOfWaiting()
{
    return this->timeOfWaiting;
}

void Patient::setTimeMedicalCare(int newTimeMedicalCare)
{
    this->timeMedicalCare = newTimeMedicalCare;
}
int Patient::getTimeMedicalCare()
{
    return this->timeMedicalCare;
}
// retorna o valor em minutos 0 - 10 - 60 - 120 - 240
int Patient::getPriority() const
{
    return static_cast<int>(this->priority);
}

string Patient::showPriority()
{
    switch (this->priority)
    {
    case PriorityTimeColor::VERMELHO:
        return "1. Emergencia [" + to_string(static_cast<int>(PriorityTimeColor::VERMELHO)) + "] min. ";
    case PriorityTimeColor::LARANJA:
        return "2. Muito Urgente [" + to_string(static_cast<int>(PriorityTimeColor::LARANJA)) + "] min. ";
    case PriorityTimeColor::AMARELO:
        return "3. Urgente [" + to_string(static_cast<int>(PriorityTimeColor::AMARELO)) + "] min. ";
    case PriorityTimeColor::VERDE:
        return "4. Pouco urgente [" + to_string(static_cast<int>(PriorityTimeColor::VERDE)) + "] min. ";
    case PriorityTimeColor::AZUL:
        return "5. Nao urgente [" + to_string(static_cast<int>(PriorityTimeColor::AZUL)) + "] min. ";
    default:
        return "Erro, prioridade não conhecida.";
    }
}

void Patient::setPriority(int newPriority)
{
    switch (newPriority)
    {
    case 1:
        this->priority = PriorityTimeColor::VERMELHO;
        break;
    case 2:
        this->priority = PriorityTimeColor::LARANJA;
        break;
    case 3:
        this->priority = PriorityTimeColor::AMARELO;
        break;
    case 4:
        this->priority = PriorityTimeColor::VERDE;
        break;
    case 5:
        this->priority = PriorityTimeColor::AZUL;
        break;
    default:
        return;
    }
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
    cout << this->id << " | " << this->name << " | " << this->age << " anos | "
         << this->complaint << " | " << ((getPriority() == -1) ? "SMPRDD" : showPriority())
         << " | " << this->arrival << " min. | "
         << this->timeReclassification << " min. | " << this->timeOfWaiting << "  min. | "
         << ((this->getTimeMedicalCare() > 0) ? to_string(this->getTimeMedicalCare()) + " min." : "NA") << " | "
         << ((this->medicalRecord.empty()) ? "SMPTR" : this->medicalRecord) << " | "
         << getStagePatient() << endl;
    cout << "----------------------------------------------------------------------------------------------------------------------------" << endl;
}

void Patient::headShowPatient()
{
    cout << " ID  |  NOME  |  IDADE  |  QUEIXA  |  PRIORIDADE  |  CHEGADA  |  RECLASSIFICACAO  | ATENDIMENTO  |  TEMPO DE ESPERA  |  PRONTUARIO  |  ESTAGIO" << endl;
    cout << "-------------------------------------------------------------------------------------------------------------------------------------------------------------------" << endl;
}

Patient::~Patient() {}
