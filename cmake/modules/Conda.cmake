# Conda helpers for CMake
#
# This module provides functions for Conda-aware package discovery.
# It should be loaded after Python has been found.

function(add_conda_to_prefix)
  if(DEFINED ENV{CONDA_PREFIX})
    set(_conda_prefix "$ENV{CONDA_PREFIX}")
    set(_conda_site_packages
        "${_conda_prefix}/lib/python${Python_VERSION_MAJOR}.${Python_VERSION_MINOR}/site-packages"
    )
    list(APPEND CMAKE_PREFIX_PATH "${_conda_site_packages}")
  endif()
endfunction()
