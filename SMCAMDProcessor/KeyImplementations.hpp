//
//  KeyImplementations.hpp
//  AMDRyzenCPUPowerManagement
//
//  Created by trulyspinach on 2/12/20.
//

#ifndef KeyImplementations_hpp
#define KeyImplementations_hpp


#include "SMCAMDProcessor.hpp"



class AMDRyzenCPUPowerManagement;


class AMDSupportVsmcValue : public VirtualSMCValue {
protected:
    AMDRyzenCPUPowerManagement *provider;
    size_t package;
    size_t core;
public:
    AMDSupportVsmcValue(AMDRyzenCPUPowerManagement *provider, size_t package, size_t core=0) : provider(provider), package(package), core(core) {}
};


class TempPackage : public AMDSupportVsmcValue { using AMDSupportVsmcValue::AMDSupportVsmcValue; protected: SMC_RESULT readAccess() override; };
class TempCore    : public AMDSupportVsmcValue { using AMDSupportVsmcValue::AMDSupportVsmcValue; protected: SMC_RESULT readAccess() override; };

class EnergyPackage: public AMDSupportVsmcValue
{ using AMDSupportVsmcValue::AMDSupportVsmcValue; protected: SMC_RESULT readAccess() override; };

// Local adaptation: fan tachometer from EC window (DSDT EC field F1LO/F1HI/F2LO/F2HI
// at offsets 0x9B..0x9E, big-endian 16-bit RPM). fan 0 -> 0x9B, fan 1 -> 0x9D.
class TachometerKey : public AMDSupportVsmcValue {
    size_t fan;
public:
    TachometerKey(AMDRyzenCPUPowerManagement *provider, size_t fan) : AMDSupportVsmcValue(provider, 0, 0), fan(fan) {}
protected:
    SMC_RESULT readAccess() override;
};

#endif /* KeyImplementations_hpp */
