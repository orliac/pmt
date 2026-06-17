#include "IPMIImpl.h"

#include <curl/curl.h>
#include <regex>
#include <stdexcept>
#include <iostream>

#include "common/Exception.h"

namespace pmt::ipmi {

namespace {
size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
  const size_t total_size = size * nmemb;
  static_cast<std::string *>(userp)->append(static_cast<char *>(contents),
                                            total_size);
  return total_size;
}
}  // namespace

IPMIImpl::IPMIImpl(const std::string &hostname)
    : curl_(curl_easy_init()), hostname_(hostname) {}

IPMIImpl::~IPMIImpl() {
  if (curl_) {
    curl_easy_cleanup(curl_);
  }
}

float IPMIImpl::ParsePower(const std::string &metrics) const {
  static const std::regex pattern(
      R"(ipmi_dcmi_power_consumption_watts(?:\{[^}]*\})?\s+([0-9]+(?:\.[0-9]+)?))",
      std::regex::icase);
  std::smatch matches;
  if (std::regex_search(metrics, matches, pattern) && matches.size() > 1) {
    try {
      return std::stof(matches[1].str());
    } catch (const std::exception &) {
      return -1.0f;
    }
  }

  return -1.0f;
}

float IPMIImpl::QueryPower() {
  const std::string url =
      "http://" + hostname_ + ":" + std::to_string(port_) + "/metrics";
  std::string response;

  curl_easy_setopt(curl_, CURLOPT_URL, url.c_str());
  curl_easy_setopt(curl_, CURLOPT_WRITEFUNCTION, WriteCallback);
  curl_easy_setopt(curl_, CURLOPT_WRITEDATA, &response);
  curl_easy_setopt(curl_, CURLOPT_TIMEOUT, 5L);
  curl_easy_setopt(curl_, CURLOPT_FOLLOWLOCATION, 1L);

  const CURLcode result = curl_easy_perform(curl_);

  if (result != CURLE_OK) {
    throw pmt::Exception(curl_easy_strerror(result));
  }

  const float watts = ParsePower(response);
  if (watts < 0) {
    throw pmt::Exception("Failed to parse IPMI power metric from /metrics");
  }

  return watts;
}

State IPMIImpl::GetState() {
  State state(1);
  state.name_[0] = "total";
  state.watt_[0] = QueryPower();
  state.timestamp_ = GetTime();
  return state;
}

}  // end namespace pmt::ipmi
