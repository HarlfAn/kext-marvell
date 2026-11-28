#ifndef Marvell88W8897Probe_hpp
#define Marvell88W8897Probe_hpp

#include <IOKit/IOService.h>
#include <IOKit/pci/IOPCIDevice.h>

class Marvell88W8897Probe : public IOService {
    OSDeclareDefaultStructors(Marvell88W8897Probe)

private:
    IOPCIDevice *fPCIDevice = nullptr;

public:
    virtual bool init(OSDictionary *dictionary = nullptr) override;
    virtual void free() override;
    virtual IOService *probe(IOService *provider, SInt32 *score) override;
    virtual bool start(IOService *provider) override;
    virtual void stop(IOService *provider) override;
};

#endif
