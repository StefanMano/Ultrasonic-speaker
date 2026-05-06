# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "E:/work/programming/mm/pico-sdk-master/tools/pioasm"
  "E:/work/programming/mm/Ultrasonic_speaker/build/pioasm"
  "E:/work/programming/mm/Ultrasonic_speaker/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm"
  "E:/work/programming/mm/Ultrasonic_speaker/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/tmp"
  "E:/work/programming/mm/Ultrasonic_speaker/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/src/PioasmBuild-stamp"
  "E:/work/programming/mm/Ultrasonic_speaker/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/src"
  "E:/work/programming/mm/Ultrasonic_speaker/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/src/PioasmBuild-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "E:/work/programming/mm/Ultrasonic_speaker/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/src/PioasmBuild-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "E:/work/programming/mm/Ultrasonic_speaker/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/src/PioasmBuild-stamp${cfgdir}") # cfgdir has leading slash
endif()
