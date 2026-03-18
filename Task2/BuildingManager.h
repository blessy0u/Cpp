#ifndef BUILDING_MANAGER_H
#define BUILDING_MANAGER_H

#include <string>
#include <vector>
#include <memory>
#include "CommonDefs.h"
#include "ConstructionProject.h"
#include "Equipment.h"

class BuildingManager {
private:
    std::string m_companyName;
    double m_financialReserve;
    double m_totalExpenses;
    double m_equipmentInvestment;
    CompanyStatus m_currentStatus;
    int m_currentWeek;
    
    std::vector<std::shared_ptr<ConstructionProject>> m_activeProjects;
    std::vector<std::shared_ptr<ConstructionProject>> m_completedProjects;
    std::vector<std::shared_ptr<Equipment>> m_equipmentFleet;

public:
    BuildingManager(const std::string& name, double startingCapital);
    ~BuildingManager() = default;

    bool addProject(const std::string& projectName, int floors, double area, 
                    const std::string& address);
    void removeProject(int projectIndex);
    void pauseProject(int projectIndex);
    void resumeProject(int projectIndex);
    void completeProject(int projectIndex);

    bool purchaseEquipment(std::shared_ptr<Equipment> equipment);
    bool sellEquipment(int equipmentIndex);
    void assignEquipmentToProject(int equipmentIndex, int projectIndex);
    void withdrawEquipmentFromProject(int equipmentIndex);

    void simulateWeek();
    void simulateWeeks(int weeks);
    
    void printCompanyReport() const;
    void printProjectsStatus() const;
    void printEquipmentStatus() const;
    double calculateTotalProfit() const;
    
    std::string getCompanyName() const { return m_companyName; }
    double getFinancialReserve() const { return m_financialReserve; }
    double getTotalExpenses() const { return m_totalExpenses; }
    CompanyStatus getStatus() const { return m_currentStatus; }
    int getCurrentWeek() const { return m_currentWeek; }
};

#endif