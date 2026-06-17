#ifndef PMT_IPMI_H_
#define PMT_IPMI_H_

#include <memory>
#include <string>
#include <string_view>

#include "common/PMT.h"

namespace pmt::ipmi {

class IPMI : public PMT {
 public:
  constexpr static inline std::string_view name = "ipmi";
  static std::unique_ptr<IPMI> Create(
      const std::string &hostname = "localhost");
};

}  // end namespace pmt::ipmi

#endif  // PMT_IPMI_H_
