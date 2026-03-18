#include "ConstructionProject.h"
#include "Equipment.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

ConstructionProject::ConstructionProject(const std::string& name, int floors, 
                                         double area, const std::string& address)
    : m_projectName(name)
    , m_siteAddress(address)
    , m_totalFloors(floors)
    , m_totalArea(area)
    , m_completedArea(0)
    , m_budget(area * 15000)
    , m_materialCost(0)
    , m_status(ProjectStatus::PLANNING)
    , m_currentPhase(ConstructionPhase::EXCAVATION)
    , m_weeksInPhase(0)
    , m_totalMoneySpent(0)
    , m_totalMaterialsUsed(0)
    , m_totalWorkHours(0) {}

void ConstructionProject::start() {
    if (m_status == ProjectStatus::PLANNING || m_status == ProjectStatus::PAUSED) {
        m_status = ProjectStatus::ACTIVE;
        std::cout << "Project \"" << m_projectName << "\" started.\n";
    }
}

void ConstructionProject::pause() {
    if (m_status == ProjectStatus::ACTIVE) {
        m_status = ProjectStatus::PAUSED;
        std::cout << "Project \"" << m_projectName << "\" paused.\n";
    }
}

void ConstructionProject::resume() {
    if (m_status == ProjectStatus::PAUSED) {
        m_status = ProjectStatus::ACTIVE;
        std::cout << "Project \"" << m_projectName << "\" resumed.\n";
    }
}

void ConstructionProject::complete() {
    m_status = ProjectStatus::COMPLETED;
    m_completedArea = m_totalArea;
    
    for (auto& equipment : m_assignedEquipment) {
        equipment->unassignFromProject();
    }
    m_assignedEquipment.clear();
}

double ConstructionProject::simulateWeek() {
    if (m_status != ProjectStatus::ACTIVE) {
        return 0.0;
    }
    
    m_weeksInPhase++;
    
    double baseProductivity = 0;
    switch (m_currentPhase) {
        case ConstructionPhase::EXCAVATION: baseProductivity = m_totalArea * 0.05; break;
        case ConstructionPhase::FOUNDATION: baseProductivity = m_totalArea * 0.04; break;
        case ConstructionPhase::FRAME_CONSTRUCTION: baseProductivity = m_totalArea * 0.06; break;
        case ConstructionPhase::ROOFING: baseProductivity = m_totalArea * 0.03; break;
        case ConstructionPhase::FACADE: baseProductivity = m_totalArea * 0.04; break;
        case ConstructionPhase::INTERIOR: baseProductivity = m_totalArea * 0.08; break;
        case ConstructionPhase::FINISHING: baseProductivity = m_totalArea * 0.07; break;
        case ConstructionPhase::LANDSCAPING: baseProductivity = m_totalArea * 0.02; break;
    }
    
    double equipmentModifier = 1.0;
    for (const auto& equipment : m_assignedEquipment) {
        if (equipment->canWorkInPhase(m_currentPhase)) {
            equipmentModifier += equipment->getEfficiencyBonus();
            m_totalWorkHours += 40;
        }
    }
    
    double weeklyProgress = baseProductivity * equipmentModifier;
    
    double remainingArea = m_totalArea - m_completedArea;
    if (weeklyProgress > remainingArea) {
        weeklyProgress = remainingArea;
    }
    
    m_completedArea += weeklyProgress;
    
    double materialsUsed = weeklyProgress * 500;
    m_totalMaterialsUsed += materialsUsed;
    m_materialCost = materialsUsed;
    
    double laborCost = weeklyProgress * 800;
    m_totalMoneySpent += (materialsUsed + laborCost);
    
    if (calculatePhaseProgress() >= 1.0) {
        advanceToNextPhase();
    }
    
    return (weeklyProgress / m_totalArea) * 100;
}

void ConstructionProject::addEquipment(std::shared_ptr<Equipment> equipment) {
    if (equipment) {
        m_assignedEquipment.push_back(equipment);
    }
}

void ConstructionProject::removeEquipment(std::shared_ptr<Equipment> equipment) {
    auto it = std::find(m_assignedEquipment.begin(), m_assignedEquipment.end(), equipment);
    if (it != m_assignedEquipment.end()) {
        m_assignedEquipment.erase(it);
    }
}

double ConstructionProject::calculatePhaseProgress() const {
    double phaseArea = m_totalArea / 8;
    int phaseIndex = static_cast<int>(m_currentPhase);
    double completedInPhase = m_completedArea - (phaseIndex * phaseArea);
    if (completedInPhase < 0) completedInPhase = 0;
    if (completedInPhase > phaseArea) completedInPhase = phaseArea;
    return completedInPhase / phaseArea;
}

double ConstructionProject::calculateWeeklyEquipmentCost() const {
    double cost = 0;
    for (const auto& equipment : m_assignedEquipment) {
        if (equipment->canWorkInPhase(m_currentPhase)) {
            cost += equipment->getOperationalCost();
        }
    }
    return cost;
}

double ConstructionProject::getWeeklyMaterialCost() const {
    return m_materialCost;
}

ConstructionPhase ConstructionProject::getNextPhase() const {
    int next = static_cast<int>(m_currentPhase) + 1;
    if (next > static_cast<int>(ConstructionPhase::LANDSCAPING)) {
        return ConstructionPhase::LANDSCAPING;
    }
    return static_cast<ConstructionPhase>(next);
}

void ConstructionProject::advanceToNextPhase() {
    if (m_currentPhase == ConstructionPhase::LANDSCAPING) {
        complete();
        return;
    }
    
    m_currentPhase = getNextPhase();
    m_weeksInPhase = 0;
    
    std::cout << "Project \"" << m_projectName << "\" advanced to phase: " 
              << phaseToString() << "\n";
}

std::string ConstructionProject::phaseToString() const {
    switch (m_currentPhase) {
        case ConstructionPhase::EXCAVATION: return "Excavation";
        case ConstructionPhase::FOUNDATION: return "Foundation";
        case ConstructionPhase::FRAME_CONSTRUCTION: return "Frame Construction";
        case ConstructionPhase::ROOFING: return "Roofing";
        case ConstructionPhase::FACADE: return "Facade";
        case ConstructionPhase::INTERIOR: return "Interior";
        case ConstructionPhase::FINISHING: return "Finishing";
        case ConstructionPhase::LANDSCAPING: return "Landscaping";
        default: return "Unknown";
    }
}

std::string ConstructionProject::statusToString() const {
    switch (m_status) {
        case ProjectStatus::PLANNING: return "Planning";
        case ProjectStatus::ACTIVE: return "Active";
        case ProjectStatus::PAUSED: return "Paused";
        case ProjectStatus::COMPLETED: return "Completed";
        case ProjectStatus::CANCELLED: return "Cancelled";
        default: return "Unknown";
    }
}

void ConstructionProject::printStatus() const {
    std::cout << "Project: \"" << m_projectName << "\" | Address: " << m_siteAddress << "\n";
    std::cout << "  Status: " << statusToString() << " | Phase: " << phaseToString() << "\n";
    std::cout << "  Progress: " << std::fixed << std::setprecision(2) << getProgress() << "%";
    std::cout << " (" << m_completedArea << "/" << m_totalArea << " m²)\n";
    std::cout << "  Costs: " << m_totalMoneySpent << " rub | Materials: " 
              << m_totalMaterialsUsed << " units\n";
    std::cout << "  Equipment on site: " << m_assignedEquipment.size() << "\n";
}