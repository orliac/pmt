#ifndef PMT_IPMIIMPL_H_
#define PMT_IPMIIMPL_H_

#include <string>

#include <curl/curl.h>

#include "IPMI.h"
#include "common/PMT.h"

namespace pmt::ipmi {

class IPMIImpl : public IPMI {
 public:
  explicit IPMIImpl(const std::string &hostname = "localhost");
  ~IPMIImpl();

 protected:
  State GetState() override;
  const char *GetDumpFilename() override { return "/tmp/pmt_ipmi.out"; }

 private:
  float QueryPower();
  float ParsePower(const std::string &metrics) const;
  CURL *curl_;
  std::string hostname_;
  int port_ = 9290;
};

}  // end namespace pmt::ipmi

#endif  // PMT_IPMIIMPL_H_
