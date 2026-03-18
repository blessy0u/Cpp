#ifndef EQUIPMENT_H
#define EQUIPMENT_H

#include <string>
#include <memory>
#include <vector>
#include "CommonDefs.h"

class ConstructionProject;

class Equipment {
protected:
    std::string m_name;
    std::string m_model;
    EquipmentType m_type;
    EquipmentStatus m_status;
    double m_purchasePrice;
    double m_operationalCostPerWeek;
    double m_efficiencyBonus;
    double m_wearLevel;
    int m_weeksInOperation;
    int m_weeksSinceMaintenance;
    std::weak_ptr<ConstructionProject> m_assignedProject;

public:
    Equipment(const std::string& name, const std::string& model, EquipmentType type,
              double price, double opCost, double efficiency);
    virtual ~Equipment() = default;

    virtual bool canWorkInPhase(ConstructionPhase phase) const = 0;
    virtual void performMaintenance() = 0;
    virtual double calculateProductivity() const = 0;
    
    bool assignToProject(std::shared_ptr<ConstructionProject> project);
    void unassignFromProject();
    void applyWear();
    void repair();
    
    std::string getName() const { return m_name; }
    std::string getModel() const { return m_model; }
    EquipmentType getType() const { return m_type; }
    EquipmentStatus getStatus() const { return m_status; }
    double getPurchasePrice() const { return m_purchasePrice; }
    double getOperationalCost() const { return m_operationalCostPerWeek; }
    double getEfficiencyBonus() const { return m_efficiencyBonus; }
    double getWearLevel() const { return m_wearLevel; }
    std::shared_ptr<ConstructionProject> getAssignedProject() const { 
        return m_assignedProject.lock(); 
    }
    
    virtual void printInfo() const;
    std::string typeToString() const;
    std::string statusToString() const;
};

class Bulldozer : public Equipment {
public:
    Bulldozer();
    bool canWorkInPhase(ConstructionPhase phase) const override;
    void performMaintenance() override;
    double calculateProductivity() const override;
};

class TowerCrane : public Equipment {
public:
    TowerCrane();
    bool canWorkInPhase(ConstructionPhase phase) const override;
    void performMaintenance() override;
    double calculateProductivity() const override;
};

class DumpTruck : public Equipment {
public:
    DumpTruck();
    bool canWorkInPhase(ConstructionPhase phase) const override;
    void performMaintenance() override;
    double calculateProductivity() const override;
};

class ConcreteMixer : public Equipment {
public:
    ConcreteMixer();
    bool canWorkInPhase(ConstructionPhase phase) const override;
    void performMaintenance() override;
    double calculateProductivity() const override;
};

class WeldingMachine : public Equipment {
public:
    WeldingMachine();
    bool canWorkInPhase(ConstructionPhase phase) const override;
    void performMaintenance() override;
    double calculateProductivity() const override;
};

class PlasteringStation : public Equipment {
public:
    PlasteringStation();
    bool canWorkInPhase(ConstructionPhase phase) const override;
    void performMaintenance() override;
    double calculateProductivity() const override;
};

class ScaffoldingSystem : public Equipment {
public:
    ScaffoldingSystem();
    bool canWorkInPhase(ConstructionPhase phase) const override;
    void performMaintenance() override;
    double calculateProductivity() const override;
};

#endif