#ifndef _patient_HPP_
#define _patient_HPP_

using namespace std;

#include <string>
#include <iostream>
#include "../enuns/enumStageOfPatientCare.h"
#include "../enuns/enumPriorityTimeColor.h"

// uma classe que representa um nó de produtos;
// representa um nó de uma lista encadeada de produto
class Patient
{

private:
    int id; // Ponteiro para o produto cadastrado e exibido no menu
    string name;
    int age;
    string complaint;
    PriorityTimeColor priority;
    int arrival;
    int timeReclassification;
    int timeMedicalCare;
    string medicalRecord;
    StageOfPatientCare stagePatient;

public:
    Patient(); // construtor vazio;
    Patient(int id, const string &name, int age, const string &complaint, int arrival, StageOfPatientCare statusPatient); // Item(const Item& copyItem); // construtor parametrizado

    int getId() const;
    void setId(int newId);

    string getName() const;
    void setName(string newName);

    int getAge() const;
    void setAge(int newAge);

    string getComplaint() const;
    void setComplaint(string newComplaint);

    string getMedicalRecord() const;
    void setMedicalRecord(string newMedicalRecord);

    void setTimeReclassification(int newTimeReclassification);
    int getTimeReclassification();

    void setTimeMedicalCare(int newTimeMedicalCare);
    int getTimeMedicalCare();

    int getPriority() const;
    string showPriority();
    void setPriority(int newPriority);

    int getArrival() const;
    void setArrival(int newArrival);

    string getStagePatient();
    void setStagePatient(StageOfPatientCare newStagePatient);

    void showPatient();
    void headShowPatient();

    ~Patient();
};

#endif
