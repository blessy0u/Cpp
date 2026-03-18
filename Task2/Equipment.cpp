#include "Equipment.h"
#include "ConstructionProject.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>

Equipment::Equipment(const std::string& name, const std::string& model, EquipmentType type,
                     double price, double opCost, double efficiency)
    : m_name(name), m_model(model), m_type(type), m_status(EquipmentStatus::AVAILABLE),
      m_purchasePrice(price), m_operationalCostPerWeek(opCost), m_efficiencyBonus(efficiency),
      m_wearLevel(0), m_weeksInOperation(0), m_weeksSinceMaintenance(0) {}

bool Equipment::assignToProject(std::shared_ptr<ConstructionProject> project) {
    if (m_status != EquipmentStatus::AVAILABLE) {
        std::cout << "Error: Equipment " << m_name << " is not available (status: " 
                  << statusToString() << ")\n";
        return false;
    }
    
    m_assignedProject = project;
    m_status = EquipmentStatus::ASSIGNED;
    return true;
}

void Equipment::unassignFromProject() {
    m_assignedProject.reset();
    m_status = EquipmentStatus::AVAILABLE;
}

void Equipment::applyWear() {
    if (m_status == EquipmentStatus::ASSIGNED) {
        m_weeksInOperation++;
        m_weeksSinceMaintenance++;
        
        m_wearLevel += 0.01;
        
        if (m_wearLevel > 1.0) m_wearLevel = 1.0;
        
        if (m_weeksSinceMaintenance > 10 && (rand() % 100) < (m_wearLevel * 20)) {
            m_status = EquipmentStatus::BROKEN;
            std::cout << "Equipment " << m_name << " has broken down!\n";
        }
        
        if (m_weeksSinceMaintenance > 15) {
            m_status = EquipmentStatus::UNDER_MAINTENANCE;
            std::cout << "Equipment " << m_name << " requires maintenance\n";
        }
    }
}

void Equipment::repair() {
    m_status = EquipmentStatus::AVAILABLE;
    m_wearLevel *= 0.7;
    m_weeksSinceMaintenance = 0;
    std::cout << "Equipment " << m_name << " has been repaired\n";
}

std::string Equipment::typeToString() const {
    switch (m_type) {
        case EquipmentType::EARTHMOVING: return "Earthmoving";
        case EquipmentType::LIFTING: return "Lifting";
        case EquipmentType::TRANSPORT: return "Transport";
        case EquipmentType::WELDING: return "Welding";
        case EquipmentType::PLASTERING: return "Plastering";
        case EquipmentType::CONCRETE: return "Concrete";
        case EquipmentType::FINISHING: return "Finishing";
        default: return "Unknown";
    }
}

std::string Equipment::statusToString() const {
    switch (m_status) {
        case EquipmentStatus::AVAILABLE: return "Available";
        case EquipmentStatus::ASSIGNED: return "Assigned";
        case EquipmentStatus::UNDER_MAINTENANCE: return "Under Maintenance";
        case EquipmentStatus::BROKEN: return "Broken";
        case EquipmentStatus::DECOMMISSIONED: return "Decommissioned";
        default: return "Unknown";
    }
}

void Equipment::printInfo() const {
    std::cout << m_name << " (" << m_model << ") - " << typeToString();
    std::cout << " | Status: " << statusToString();
    std::cout << " | Price: " << m_purchasePrice << " rub";
    std::cout << " | Operation: " << m_operationalCostPerWeek << " rub/week";
    std::cout << " | Wear: " << std::fixed << std::setprecision(1) << (m_wearLevel * 100) << "%";
    
    if (auto project = m_assignedProject.lock()) {
        std::cout << " | Assigned to: \"" << project->getName() << "\"";
    }
    std::cout << "\n";
}

Bulldozer::Bulldozer() : Equipment("Bulldozer", "D9R", EquipmentType::EARTHMOVING, 
                                   850000, 25000, 0.3) {}

bool Bulldozer::canWorkInPhase(ConstructionPhase phase) const {
    return phase == ConstructionPhase::EXCAVATION || 
           phase == ConstructionPhase::LANDSCAPING;
}

void Bulldozer::performMaintenance() {
    std::cout << "Bulldozer: oil change, track inspection\n";
    m_wearLevel *= 0.6;
    m_weeksSinceMaintenance = 0;
    m_status = EquipmentStatus::AVAILABLE;
}

double Bulldozer::calculateProductivity() const {
    return 150 * (1.0 - m_wearLevel * 0.5);
}

TowerCrane::TowerCrane() : Equipment("Tower Crane", "KB-403", EquipmentType::LIFTING,
                                     1200000, 40000, 0.4) {}

bool TowerCrane::canWorkInPhase(ConstructionPhase phase) const {
    return phase == ConstructionPhase::FRAME_CONSTRUCTION || 
           phase == ConstructionPhase::ROOFING ||
           phase == ConstructionPhase::FACADE;
}

void TowerCrane::performMaintenance() {
    std::cout << "Tower Crane: cable inspection, mechanism lubrication\n";
    m_wearLevel *= 0.5;
    m_weeksSinceMaintenance = 0;
    m_status = EquipmentStatus::AVAILABLE;
}

double TowerCrane::calculateProductivity() const {
    return 80 * (1.0 - m_wearLevel * 0.4);
}

DumpTruck::DumpTruck() : Equipment("Dump Truck", "Howo 6x4", EquipmentType::TRANSPORT,
                                   450000, 30000, 0.25) {}

bool DumpTruck::canWorkInPhase(ConstructionPhase phase) const {
    return phase == ConstructionPhase::EXCAVATION || 
           phase == ConstructionPhase::LANDSCAPING;
}

void DumpTruck::performMaintenance() {
    std::cout << "Dump Truck: oil change, engine check\n";
    m_wearLevel *= 0.7;
    m_weeksSinceMaintenance = 0;
    m_status = EquipmentStatus::AVAILABLE;
}

double DumpTruck::calculateProductivity() const {
    return 120 * (1.0 - m_wearLevel * 0.6);
}

ConcreteMixer::ConcreteMixer() : Equipment("Concrete Mixer", "CemenTech", EquipmentType::CONCRETE,
                                           350000, 15000, 0.2) {}

bool ConcreteMixer::canWorkInPhase(ConstructionPhase phase) const {
    return phase == ConstructionPhase::FOUNDATION || 
           phase == ConstructionPhase::FRAME_CONSTRUCTION;
}

void ConcreteMixer::performMaintenance() {
    std::cout << "Concrete Mixer: drum cleaning, drive check\n";
    m_wearLevel *= 0.7;
    m_weeksSinceMaintenance = 0;
    m_status = EquipmentStatus::AVAILABLE;
}

double ConcreteMixer::calculateProductivity() const {
    return 60 * (1.0 - m_wearLevel * 0.5);
}

WeldingMachine::WeldingMachine() : Equipment("Welding Machine", "Lincoln", EquipmentType::WELDING,
                                             150000, 8000, 0.15) {}

bool WeldingMachine::canWorkInPhase(ConstructionPhase phase) const {
    return phase == ConstructionPhase::FRAME_CONSTRUCTION ||
           phase == ConstructionPhase::FACADE;
}

void WeldingMachine::performMaintenance() {
    std::cout << "Welding Machine: electrode replacement, cable check\n";
    m_wearLevel *= 0.8;
    m_weeksSinceMaintenance = 0;
    m_status = EquipmentStatus::AVAILABLE;
}

double WeldingMachine::calculateProductivity() const {
    return 40 * (1.0 - m_wearLevel * 0.7);
}

PlasteringStation::PlasteringStation() : Equipment("Plastering Station", "PFT G4", EquipmentType::PLASTERING,
                                                   450000, 18000, 0.35) {}

bool PlasteringStation::canWorkInPhase(ConstructionPhase phase) const {
    return phase == ConstructionPhase::INTERIOR ||
           phase == ConstructionPhase::FINISHING;
}

void PlasteringStation::performMaintenance() {
    std::cout << "Plastering Station: nozzle cleaning, pump check\n";
    m_wearLevel *= 0.6;
    m_weeksSinceMaintenance = 0;
    m_status = EquipmentStatus::AVAILABLE;
}

double PlasteringStation::calculateProductivity() const {
    return 200 * (1.0 - m_wearLevel * 0.3);
}

ScaffoldingSystem::ScaffoldingSystem() : Equipment("Scaffolding", "FrameScaf", EquipmentType::FINISHING,
                                                   80000, 5000, 0.1) {}

bool ScaffoldingSystem::canWorkInPhase(ConstructionPhase phase) const {
    return phase == ConstructionPhase::FACADE ||
           phase == ConstructionPhase::INTERIOR ||
           phase == ConstructionPhase::FINISHING;
}

void ScaffoldingSystem::performMaintenance() {
    std::cout << "Scaffolding: fastener check, damaged element replacement\n";
    m_wearLevel *= 0.9;
    m_weeksSinceMaintenance = 0;
    m_status = EquipmentStatus::AVAILABLE;
}

double ScaffoldingSystem::calculateProductivity() const {
    return 30 * (1.0 - m_wearLevel * 0.2);
}