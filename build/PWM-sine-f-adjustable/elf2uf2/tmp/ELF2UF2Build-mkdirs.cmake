# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "E:/work/programming/mm/pico-sdk-master/tools/elf2uf2"
  "E:/work/programming/mm/Ultrasonic_speaker/build/elf2uf2"
  "E:/work/programming/mm/Ultrasonic_speaker/build/PWM-sine-f-adjustable/elf2uf2"
  "E:/work/programming/mm/Ultrasonic_speaker/build/PWM-sine-f-adjustable/elf2uf2/tmp"
  "E:/work/programming/mm/Ultrasonic_speaker/build/PWM-sine-f-adjustable/elf2uf2/src/ELF2UF2Build-stamp"
  "E:/work/programming/mm/Ultrasonic_speaker/build/PWM-sine-f-adjustable/elf2uf2/src"
  "E:/work/programming/mm/Ultrasonic_speaker/build/PWM-sine-f-adjustable/elf2uf2/src/ELF2UF2Build-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "E:/work/programming/mm/Ultrasonic_speaker/build/PWM-sine-f-adjustable/elf2uf2/src/ELF2UF2Build-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "E:/work/programming/mm/Ultrasonic_speaker/build/PWM-sine-f-adjustable/elf2uf2/src/ELF2UF2Build-stamp${cfgdir}") # cfgdir has leading slash
endif()
