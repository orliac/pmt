#include "IPMI.h"
#include "IPMIImpl.h"

namespace pmt::ipmi {

std::unique_ptr<IPMI> IPMI::Create(const std::string &hostname) {
  return std::make_unique<IPMIImpl>(hostname);
}

}  // end namespace pmt::ipmi
