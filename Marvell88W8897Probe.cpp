#include "Marvell88W8897Probe.hpp"
#include <IOKit/IOLib.h>

#define super IOService
OSDefineMetaClassAndStructors(Marvell88W8897Probe, IOService)

bool Marvell88W8897Probe::init(OSDictionary *dictionary) {
    if (!super::init(dictionary)) {
        return false;
    }
    IOLog("Marvell88W8897Probe[%p]::init\n", this);
    return true;
}

void Marvell88W8897Probe::free() {
    IOLog("Marvell88W8897Probe[%p]::free\n", this);
    super::free();
}

IOService *Marvell88W8897Probe::probe(IOService *provider, SInt32 *score) {
    IOPCIDevice *pci = OSDynamicCast(IOPCIDevice, provider);
    if (!pci) {
        return nullptr;
    }

    UInt16 vendor = pci->configRead16(kIOPCIConfigVendorID);
    UInt16 device = pci->configRead16(kIOPCIConfigDeviceID);
    IOLog("Marvell88W8897Probe::probe matched PCI vendor=0x%04x device=0x%04x\n", vendor, device);

    if (vendor != 0x11ab || device != 0x2b38) {
        return nullptr;
    }

    if (score) {
        *score = 100000;
    }
    return super::probe(provider, score);
}

bool Marvell88W8897Probe::start(IOService *provider) {
    fPCIDevice = OSDynamicCast(IOPCIDevice, provider);
    if (!fPCIDevice) {
        return false;
    }

    fPCIDevice->retain();
    if (!fPCIDevice->open(this)) {
        IOLog("Marvell88W8897Probe::start failed to open IOPCIDevice\n");
        fPCIDevice->release();
        fPCIDevice = nullptr;
        return false;
    }

    fPCIDevice->setMemoryEnable(true);
    fPCIDevice->setBusMasterEnable(true);

    UInt32 bar0 = fPCIDevice->configRead32(kIOPCIConfigBaseAddress0);
    UInt32 bar2 = fPCIDevice->configRead32(kIOPCIConfigBaseAddress2);
    IOLog("Marvell88W8897Probe::start BAR0=0x%08x BAR2=0x%08x\n", bar0, bar2);

    return super::start(provider);
}

void Marvell88W8897Probe::stop(IOService *provider) {
    IOLog("Marvell88W8897Probe::stop\n");
    if (fPCIDevice) {
        fPCIDevice->close(this);
        fPCIDevice->release();
        fPCIDevice = nullptr;
    }
    super::stop(provider);
}
