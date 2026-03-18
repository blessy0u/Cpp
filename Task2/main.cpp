#include <iostream>
#include <locale>
#include <cstdlib>
#include <ctime>
#include <memory>
#include "BuildingManager.h"

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    
    std::cout << "=== CONSTRUCTION MANAGEMENT SYSTEM ===\n\n";
    
    BuildingManager company("MegaStroy", 5000000);
    
    std::cout << "\n--- ADDING PROJECTS ---\n";
    company.addProject("Residential Complex 'Sunny Coast'", 17, 8500, "15 Embankment St");
    company.addProject("Business Center 'Plaza'", 12, 6200, "45 Lenin Ave");
    company.addProject("Shopping Mall 'Rainbow'", 4, 12500, "8 Builders St");
    
    std::cout << "\n--- PURCHASING EQUIPMENT ---\n";
    company.purchaseEquipment(std::make_shared<Bulldozer>());
    company.purchaseEquipment(std::make_shared<Bulldozer>());
    company.purchaseEquipment(std::make_shared<TowerCrane>());
    company.purchaseEquipment(std::make_shared<TowerCrane>());
    company.purchaseEquipment(std::make_shared<DumpTruck>());
    company.purchaseEquipment(std::make_shared<DumpTruck>());
    company.purchaseEquipment(std::make_shared<ConcreteMixer>());
    company.purchaseEquipment(std::make_shared<WeldingMachine>());
    company.purchaseEquipment(std::make_shared<PlasteringStation>());
    company.purchaseEquipment(std::make_shared<ScaffoldingSystem>());
    
    std::cout << "\n--- ASSIGNING EQUIPMENT TO PROJECTS ---\n";
    company.assignEquipmentToProject(0, 0);
    company.assignEquipmentToProject(1, 1);
    company.assignEquipmentToProject(2, 0);
    company.assignEquipmentToProject(3, 1);
    company.assignEquipmentToProject(4, 0);
    company.assignEquipmentToProject(5, 2);
    company.assignEquipmentToProject(6, 0);
    company.assignEquipmentToProject(7, 2);
    company.assignEquipmentToProject(8, 1);
    company.assignEquipmentToProject(9, 2);
    
    std::cout << "\n--- STARTING PROJECTS ---\n";
    company.resumeProject(0);
    company.resumeProject(1);
    company.resumeProject(2);
    
    std::cout << "\n=== CONSTRUCTION BEGINS ===\n";
    
    for (int week = 1; week <= 6; week++) {
        company.simulateWeek();
        
        if (week == 3) {
            std::cout << "\n>>> Pausing project 1 for budget review <<<\n";
            company.pauseProject(1);
        }
        
        if (week == 5) {
            std::cout << "\n>>> Resuming project 1 <<<\n";
            company.resumeProject(1);
        }
    }
    
    company.printProjectsStatus();
    company.printEquipmentStatus();
    company.printCompanyReport();
    
    std::cout << "\n=== CONTINUING CONSTRUCTION ===\n";
    company.simulateWeeks(4);
    
    std::cout << "\n--- EQUIPMENT FLEET OPTIMIZATION ---\n";
    company.withdrawEquipmentFromProject(4);
    company.sellEquipment(4);
    
    company.simulateWeeks(3);
    
    std::cout << "\n";
    company.printCompanyReport();
    company.printProjectsStatus();
    
    std::cout << "\n=== SIMULATION COMPLETED ===\n";
    
    return 0;
}