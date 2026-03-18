#ifndef COMMON_DEFS_H
#define COMMON_DEFS_H

enum class ConstructionPhase {
    EXCAVATION,
    FOUNDATION,
    FRAME_CONSTRUCTION,
    ROOFING,
    FACADE,
    INTERIOR,
    FINISHING,
    LANDSCAPING
};

enum class ProjectStatus {
    PLANNING,
    ACTIVE,
    PAUSED,
    COMPLETED,
    CANCELLED
};

enum class CompanyStatus {
    ACTIVE,
    BANKRUPT,
    RESTRUCTURING
};

enum class EquipmentType {
    EARTHMOVING,
    LIFTING,
    TRANSPORT,
    WELDING,
    PLASTERING,
    CONCRETE,
    FINISHING
};

enum class EquipmentStatus {
    AVAILABLE,
    ASSIGNED,
    UNDER_MAINTENANCE,
    BROKEN,
    DECOMMISSIONED
};

#endif