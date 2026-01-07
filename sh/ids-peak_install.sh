#!/bin/bash

#IDS_PEAK=ids-peak-with-ueyetl_2.18.1.0-132_amd64
IDS_PEAK=ids-peak-with-ueyetl_2.19.0.0-260_amd64

#sudo tar -C /opt -xvf ~/IDS/${IDS_PEAK}.tgz
sudo ln  -s /opt/${IDS_PEAK}/include/peak_common   /opt/${IDS_PEAK}/include/ids-peak/peak_common
sudo ln  -s /opt/${IDS_PEAK}/include/peak_common_c /opt/${IDS_PEAK}/include/ids-peak/peak_common_c

# Add to CMakeLists.txt:
# set(CMAKE_PREFIX_PATH /opt/ids-peak-with-ueyetl_2.18.1.0-132_amd64)