#ifndef CONSTRUCTION_PROJECT_H
#define CONSTRUCTION_PROJECT_H

#include <string>
#include <vector>
#include <memory>
#include "CommonDefs.h"

class Equipment;

class ConstructionProject {
private:
    std::string m_projectName;
    std::string m_siteAddress;
    int m_totalFloors;
    double m_totalArea;
    double m_completedArea;
    double m_budget;
    double m_materialCost;
    ProjectStatus m_status;
    ConstructionPhase m_currentPhase;
    int m_weeksInPhase;
    std::vector<std::shared_ptr<Equipment>> m_assignedEquipment;
    double m_totalMoneySpent;
    double m_totalMaterialsUsed;
    double m_totalWorkHours;

public:
    ConstructionProject(const std::string& name, int floors, double area, 
                        const std::string& address);
    ~ConstructionProject() = default;

    void start();
    void pause();
    void resume();
    void complete();
    
    double simulateWeek();
    void addEquipment(std::shared_ptr<Equipment> equipment);
    void removeEquipment(std::shared_ptr<Equipment> equipment);
    
    double calculatePhaseProgress() const;
    double calculateWeeklyEquipmentCost() const;
    double getWeeklyMaterialCost() const;
    ConstructionPhase getNextPhase() const;
    void advanceToNextPhase();
    
    std::string getName() const { return m_projectName; }
    double getProgress() const { return (m_completedArea / m_totalArea) * 100; }
    double getTotalCost() const { return m_budget; }
    ProjectStatus getStatus() const { return m_status; }
    ConstructionPhase getCurrentPhase() const { return m_currentPhase; }
    double getTotalMoneySpent() const { return m_totalMoneySpent; }
    double getTotalMaterialsUsed() const { return m_totalMaterialsUsed; }
    
    std::string phaseToString() const;
    std::string statusToString() const;
    void printStatus() const;
};

#endif