#include "BuildingManager.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

BuildingManager::BuildingManager(const std::string& name, double startingCapital)
    : m_companyName(name)
    , m_financialReserve(startingCapital)
    , m_totalExpenses(0)
    , m_equipmentInvestment(0)
    , m_currentStatus(CompanyStatus::ACTIVE)
    , m_currentWeek(0) {
    
    std::cout << "=== Construction Company \"" << m_companyName << "\" Created ===\n";
    std::cout << "Starting capital: " << std::fixed << std::setprecision(2) 
              << m_financialReserve << " rub.\n\n";
}

bool BuildingManager::addProject(const std::string& projectName, int floors, 
                                  double area, const std::string& address) {
    if (m_financialReserve < 50000) {
        std::cout << "Error: Insufficient funds to start new project!\n";
        return false;
    }
    
    auto project = std::make_shared<ConstructionProject>(projectName, floors, area, address);
    m_activeProjects.push_back(project);
    
    m_financialReserve -= 50000;
    m_totalExpenses += 50000;
    
    std::cout << "New project added: " << projectName << "\n";
    std::cout << "Address: " << address << "\n";
    std::cout << "Floors: " << floors << ", area: " << area << " m²\n\n";
    
    return true;
}

void BuildingManager::removeProject(int projectIndex) {
    if (projectIndex >= 0 && static_cast<size_t>(projectIndex) < m_activeProjects.size()) {
        auto& project = m_activeProjects[projectIndex];
        
        for (auto& equipment : m_equipmentFleet) {
            if (equipment->getAssignedProject() == project) {
                equipment->unassignFromProject();
            }
        }
        
        std::cout << "Project \"" << project->getName() << "\" removed.\n";
        m_activeProjects.erase(m_activeProjects.begin() + projectIndex);
    }
}

void BuildingManager::pauseProject(int projectIndex) {
    if (projectIndex >= 0 && static_cast<size_t>(projectIndex) < m_activeProjects.size()) {
        m_activeProjects[projectIndex]->pause();
    }
}

void BuildingManager::resumeProject(int projectIndex) {
    if (projectIndex >= 0 && static_cast<size_t>(projectIndex) < m_activeProjects.size()) {
        m_activeProjects[projectIndex]->resume();
    }
}

void BuildingManager::completeProject(int projectIndex) {
    if (projectIndex >= 0 && static_cast<size_t>(projectIndex) < m_activeProjects.size()) {
        auto project = m_activeProjects[projectIndex];
        
        if (project->getProgress() >= 99.9) {
            project->complete();
            m_completedProjects.push_back(project);
            
            double payment = project->getTotalCost() * 1.3;
            m_financialReserve += payment;
            
            std::cout << "PROJECT COMPLETED: " << project->getName() << "\n";
            std::cout << "Payment received: " << payment << " rub.\n\n";
            
            m_activeProjects.erase(m_activeProjects.begin() + projectIndex);
        } else {
            std::cout << "Cannot complete project: progress only " 
                      << project->getProgress() << "%\n";
        }
    }
}

bool BuildingManager::purchaseEquipment(std::shared_ptr<Equipment> equipment) {
    double cost = equipment->getPurchasePrice();
    
    if (m_financialReserve < cost) {
        std::cout << "Error: Insufficient funds to purchase " 
                  << equipment->getName() << "\n";
        return false;
    }
    
    m_equipmentFleet.push_back(equipment);
    m_financialReserve -= cost;
    m_equipmentInvestment += cost;
    m_totalExpenses += cost;
    
    std::cout << "EQUIPMENT PURCHASED: " << equipment->getName() << "\n";
    std::cout << "Cost: " << cost << " rub.\n";
    std::cout << "Remaining funds: " << m_financialReserve << " rub.\n\n";
    
    return true;
}

bool BuildingManager::sellEquipment(int equipmentIndex) {
    if (equipmentIndex < 0 || static_cast<size_t>(equipmentIndex) >= m_equipmentFleet.size()) {
        return false;
    }
    
    auto equipment = m_equipmentFleet[equipmentIndex];
    
    if (equipment->getAssignedProject() != nullptr) {
        std::cout << "Error: Equipment " << equipment->getName() 
                  << " is assigned to a project and cannot be sold!\n";
        return false;
    }
    
    double salePrice = equipment->getPurchasePrice() * 0.6;
    m_financialReserve += salePrice;
    
    std::cout << "EQUIPMENT SOLD: " << equipment->getName() << "\n";
    std::cout << "Sale price: " << salePrice << " rub.\n";
    
    m_equipmentFleet.erase(m_equipmentFleet.begin() + equipmentIndex);
    return true;
}

void BuildingManager::assignEquipmentToProject(int equipmentIndex, int projectIndex) {
    if (equipmentIndex < 0 || static_cast<size_t>(equipmentIndex) >= m_equipmentFleet.size() ||
        projectIndex < 0 || static_cast<size_t>(projectIndex) >= m_activeProjects.size()) {
        std::cout << "Error: Invalid equipment or project index\n";
        return;
    }
    
    auto equipment = m_equipmentFleet[equipmentIndex];
    auto project = m_activeProjects[projectIndex];
    
    if (equipment->assignToProject(project)) {
        project->addEquipment(equipment);
        std::cout << "Equipment " << equipment->getName() 
                  << " assigned to project \"" << project->getName() << "\"\n";
    }
}

void BuildingManager::withdrawEquipmentFromProject(int equipmentIndex) {
    if (equipmentIndex < 0 || static_cast<size_t>(equipmentIndex) >= m_equipmentFleet.size()) {
        return;
    }
    
    auto equipment = m_equipmentFleet[equipmentIndex];
    auto project = equipment->getAssignedProject();
    
    if (project != nullptr) {
        project->removeEquipment(equipment);
        equipment->unassignFromProject();
        std::cout << "Equipment " << equipment->getName() << " withdrawn from project\n";
    }
}

void BuildingManager::simulateWeek() {
    m_currentWeek++;
    
    std::cout << "\n========== WEEK " << m_currentWeek << " ==========\n";
    
    for (auto& project : m_activeProjects) {
        if (project->getStatus() == ProjectStatus::ACTIVE) {
            double weeklyProgress = project->simulateWeek();
            
            double materialCost = project->getWeeklyMaterialCost();
            double equipmentCost = project->calculateWeeklyEquipmentCost();
            
            m_financialReserve -= (materialCost + equipmentCost);
            m_totalExpenses += (materialCost + equipmentCost);
            
            std::cout << "Project \"" << project->getName() << "\": "
                      << "progress +" << weeklyProgress << "%, "
                      << "costs: " << (materialCost + equipmentCost) << " rub.\n";
        }
    }
    
    for (auto& equipment : m_equipmentFleet) {
        equipment->applyWear();
    }
    
    if (m_financialReserve < 0) {
        m_currentStatus = CompanyStatus::BANKRUPT;
        std::cout << "WARNING! Company is on the verge of bankruptcy!\n";
    }
    
    std::cout << "Current budget: " << m_financialReserve << " rub.\n";
    std::cout << "=================================\n";
}

void BuildingManager::simulateWeeks(int weeks) {
    for (int week = 0; week < weeks; week++) {
        simulateWeek();
        
        for (size_t i = 0; i < m_activeProjects.size(); ) {
            if (m_activeProjects[i]->getProgress() >= 99.9) {
                completeProject(static_cast<int>(i));
            } else {
                i++;
            }
        }
    }
}

void BuildingManager::printCompanyReport() const {
    std::cout << "\n========== COMPANY REPORT ==========\n";
    std::cout << "Company: " << m_companyName << "\n";
    std::cout << "Status: ";
    switch (m_currentStatus) {
        case CompanyStatus::ACTIVE: std::cout << "Active"; break;
        case CompanyStatus::BANKRUPT: std::cout << "Bankrupt"; break;
        case CompanyStatus::RESTRUCTURING: std::cout << "Restructuring"; break;
    }
    std::cout << "\nCurrent week: " << m_currentWeek << "\n";
    std::cout << "Financial reserve: " << std::fixed << std::setprecision(2) 
              << m_financialReserve << " rub.\n";
    std::cout << "Total expenses: " << m_totalExpenses << " rub.\n";
    std::cout << "Equipment investment: " << m_equipmentInvestment << " rub.\n";
    
    double profit = (m_financialReserve + m_totalExpenses) - m_equipmentInvestment;
    std::cout << "Estimated profit: " << profit << " rub.\n";
    
    std::cout << "Active projects: " << m_activeProjects.size() << "\n";
    std::cout << "Completed projects: " << m_completedProjects.size() << "\n";
    std::cout << "Equipment units: " << m_equipmentFleet.size() << "\n";
    std::cout << "====================================\n";
}

void BuildingManager::printProjectsStatus() const {
    std::cout << "\n--- CURRENT PROJECTS ---\n";
    for (size_t i = 0; i < m_activeProjects.size(); i++) {
        std::cout << "[" << i << "] ";
        m_activeProjects[i]->printStatus();
    }
    
    if (m_activeProjects.empty()) {
        std::cout << "No active projects.\n";
    }
}

void BuildingManager::printEquipmentStatus() const {
    std::cout << "\n--- AVAILABLE EQUIPMENT ---\n";
    for (size_t i = 0; i < m_equipmentFleet.size(); i++) {
        std::cout << "[" << i << "] ";
        m_equipmentFleet[i]->printInfo();
    }
    
    if (m_equipmentFleet.empty()) {
        std::cout << "No equipment.\n";
    }
}

double BuildingManager::calculateTotalProfit() const {
    double totalIncome = 0;
    for (const auto& project : m_completedProjects) {
        totalIncome += project->getTotalCost() * 1.3;
    }
    return totalIncome - m_totalExpenses;
}