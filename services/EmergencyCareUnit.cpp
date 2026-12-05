#include "../models/EmergencyCareUnit.hpp"

// implementação da classe Hospital
EmergencyCareUnit::EmergencyCareUnit()
{
    this->nameEmergencyCareUnit = "UPA Sentinela";
}

EmergencyCareUnit::EmergencyCareUnit(const string &nameEmergencyCareUnit)
{
    this->nameEmergencyCareUnit = nameEmergencyCareUnit;
}

string EmergencyCareUnit::getNameEmergencyCareUnit()
{
    return this->nameEmergencyCareUnit;
}

Shift& EmergencyCareUnit::getShiftLast(){
    return this->listShifts.back();
}

int EmergencyCareUnit::getCountListShifts()
{
    return this->listShifts.size();
}

bool EmergencyCareUnit::isEmpty()
{
    return this->listShifts.empty();
}

void EmergencyCareUnit::AddListShifts(Shift shift)
{
    this->listShifts.push_back(shift);
}

EmergencyCareUnit::~EmergencyCareUnit()
{
    this->listShifts.clear();
    this->nameEmergencyCareUnit = "";
    cout << "Sistema UPA finalizado, dados removidos da memoria!\n\nAte mais!!\n[ remetente: destrutor class EmergencyCareUnit da UPA ]\n\n" << endl;
}
