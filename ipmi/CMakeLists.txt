project(pmt-ipmi)

find_package(CURL REQUIRED)

include(AddSensor)
set(LINK_LIBRARIES CURL::libcurl Threads::Threads)
set(INCLUDE_DIRECTORIES ${CURL_INCLUDE_DIRS})

add_sensor(
  SENSOR_NAME
  "ipmi"
  HEADER
  IPMI.h
  SRC_FILES
  IPMI.cpp
  IPMIImpl.cpp
  LINK_LIBRARIES
  ${LINK_LIBRARIES}
  INCLUDE_DIRECTORIES
  ${INCLUDE_DIRECTORIES})
